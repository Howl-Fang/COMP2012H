#include "search_engine.h"
#include <utility>
#include <fstream>
#include <sstream>
#include <regex>

const double SearchEngine::TITLE_BOOST_FACTOR = 2.5;

// Borrowed from StackOverflow, see https://stackoverflow.com/questions/12971499/how-to-get-the-file-separator-symbol-in-standard-c-c-or for more information.
inline char path_separator() {
	#if defined _WIN32 || defined __CYGWIN__
    	return '\\';
	#else
    	return '/';
	#endif
}

SearchEngine::SearchEngine(std::string doc_path, int max_results) : max_results(max_results) {
	std::regex punct("\\(|\\)|,|\\.|\"|!|\\?");
	int id = 0;

	std::ifstream file(doc_path + path_separator() + "index.txt");
	List<std::string> files;
	std::string line;
	while (std::getline(file, line)) {
		files.add(line);
	}
	file.close();
	// std::cout << "Q:" << files.size() << std::endl;

	for (int i = 0; i < files.size(); i++) {
		std::ifstream cur_file(doc_path + path_separator() + files[i]);
		std::string title, body;
		std::getline(cur_file, title);
		std::getline(cur_file, body);
		title = std::regex_replace(title, punct, "");
		body = std::regex_replace(body, punct, "");

		for (char& ref : title) {
			ref = tolower(ref);
		}
		for (char& ref : body) {
			ref = tolower(ref);
		}

		std::stringstream title_stream(title);
		std::stringstream body_stream(body);
		Map<std::string, int> title_map, body_map;
		while (std::getline(title_stream, line, ' ')) {
			if (title_map.has_key(line)) {
				title_map.get(line) += 1;
			} else {
				title_map.put(line, 1);
			}
		}
		while (std::getline(body_stream, line, ' ')) {
			if (body_map.has_key(line)) {
				body_map.get(line) += 1;
			} else {
				body_map.put(line, 1);
			}
		}
		Document* doc = new Document(id, title, title_map, body_map);
		docs.add(doc);
		id++;

		cur_file.close();
	}
}


// Write your code here!

SearchEngine::~SearchEngine(){
	// delete docs;
	for(int i=0; i<docs.size(); i++){
		if(docs[i] != nullptr) delete docs[i];
	}
}

void SearchEngine::set_stopwords(const List<std::string>& stopwords){
	this->stopwords = stopwords;
}

const List<std::string>& SearchEngine::get_stopwords() const{
	return stopwords;
}

const List<Document*>& SearchEngine::get_docs() const{
	return docs;
}

Map<Document*, double> SearchEngine::query(const List<std::string>& query) const{
	// SearchVector queryVector(Map<std::string, int>(List<std::pair<std::string, int>>().add(std::pair(query, 1))))
	Map<std::string, int> weighted_query;
	for(int i=0; i<query.size(); i++){
		weighted_query.put(query[i], 1);
	}
	
	return this->query(weighted_query);
}

Map<Document*, double> SearchEngine::query(const Map<std::string, int>& weighted_query) const{ // descending or ascending?
	SearchVector queryVector(weighted_query);
	
	List<std::pair<Document*, double>> cosSimList;
	for(int i=0; i<docs.size(); i++){
		double thisCosSim;
		// SearchVector thisTitleVector(docs[i]->get_title_frequencies());
		SearchVector thisTitleVector(docs[i]->to_title_vector(stopwords));
		thisCosSim = thisTitleVector.cosine_similarity(queryVector);
		thisCosSim *= TITLE_BOOST_FACTOR; // give title bonus
		
		// SearchVector thisBodyVector(docs[i]->get_body_frequencies());
		SearchVector thisBodyVector(docs[i]->to_body_vector(stopwords));
		thisCosSim += thisBodyVector.cosine_similarity(queryVector);
		
		// insert to the right place, more efficient than the sort(), descending order
		int j;
		for(j=0; j<cosSimList.size(); j++){
			if(cosSimList[j].second < thisCosSim){
				break;
			}
		}
		cosSimList.add(std::pair<Document*, double>(docs[i], thisCosSim));
		for(int k=cosSimList.size()-1; k>j; k--){
			std::swap(cosSimList[k], cosSimList[k-1]);
		}
	}
	
	auto DropNoSim = [](std::pair<Document*, double> item) -> bool { return item.second >= 1e-10;};
	cosSimList = cosSimList.filter(DropNoSim).limit(max_results);
	// cosSimList = cosSimList.limit(max_results);
	
	return Map<Document*, double>(cosSimList);
}


Map<Document*, double> SearchEngine::suggest_similar(const Document* doc) const{
	Map<Document*, double> titleMap, bodyMap, theMap;
	// std::cout << "qq" << std::endl;
	titleMap = query(doc->get_title_frequencies());
	// double boost = TITLE_BOOST_FACTOR;
	auto mulTITLEBOOST = [](std::pair<Document*, double> item)
		-> std::pair<Document*, double> {
			return std::pair<Document*, double>(item.first, item.second * TITLE_BOOST_FACTOR);
	};
	// List<std::pair<Document*, double>> tempList = titleMap.as_pairs();
	// tempList.map<std::pair<Document*, double>>(mulTITLEBOOST);
	titleMap = Map<Document*, double>(titleMap.as_pairs().map<std::pair<Document*, double>>(mulTITLEBOOST));

	bodyMap = query(doc->get_body_frequencies());

	auto plus = [](double a, double b) -> double { return a + b; };

	theMap = titleMap.merge(bodyMap, plus);
	theMap.delete_key(const_cast<Document* const>(doc));
	return theMap;
}

// Map<Document*, double> SearchEngine::suggest_similar(const Document* doc) const {
// 	SearchVector doc_title = doc->to_title_vector(this->stopwords);
// 	SearchVector doc_body = doc->to_body_vector(this->stopwords);
// 	Map<Document*, double> results;
// 	for (int i = 0; i < docs.size(); i++) {
// 		if (!(*doc == *docs[i])) {
// 			SearchVector cur_title = docs[i]->to_title_vector(this->stopwords);
// 			SearchVector cur_body = docs[i]->to_body_vector(this->stopwords);
// 			double score = cur_title.cosine_similarity(doc_title);
// 			score *= SearchEngine::TITLE_BOOST_FACTOR;
// 			score *= SearchEngine::TITLE_BOOST_FACTOR;

// 			double title_body = cur_title.cosine_similarity(doc_body);
// 			score += (title_body * SearchEngine::TITLE_BOOST_FACTOR);
			
// 			double body_title = cur_body.cosine_similarity(doc_title);
// 			score += (body_title * SearchEngine::TITLE_BOOST_FACTOR);

// 			double body_body = cur_body.cosine_similarity(doc_body);
// 			score += body_body;

// 			if (score != 0) {
// 				results.put(docs[i], score);
// 			}
// 		}
// 	}
// 	List<std::pair<Document*, double>> sorted = results.as_pairs().sort([](std::pair<Document*, double> left, std::pair<Document*, double> right) {
// 		if (left.second == right.second) {
// 			return 0;
// 		} else if (left.second > right.second) {
// 			return -1;
// 		} else {
// 			return 1;
// 		}
// 	});
// 	if (this->max_results != -1) {
// 		return Map<Document*, double>(sorted.limit(this->max_results));
// 	}
// 	return Map<Document*, double>(sorted);
// }

// Map<Document*, double> SearchEngine::suggest_similar(const Document* doc) const {
//     Map<Document*, double> similarity_scores;
    
//     SearchVector doc_title_vec = doc->to_title_vector(stopwords);
//     SearchVector doc_body_vec = doc->to_body_vector(stopwords);
    
//     for (int i = 0; i < docs.size(); i++) {
//         Document* current_doc = docs[i];
        
//         // Skip the document itself
//         if (current_doc == doc) {
//             continue;
//         }
        
//         SearchVector current_title_vec = current_doc->to_title_vector(stopwords);
//         SearchVector current_body_vec = current_doc->to_body_vector(stopwords);
        
//         double title_title_sim = doc_title_vec.cosine_similarity(current_title_vec) * 
//                                 TITLE_BOOST_FACTOR * TITLE_BOOST_FACTOR;
        
//         double body_title_sim = doc_body_vec.cosine_similarity(current_title_vec) * 
//                                TITLE_BOOST_FACTOR;
        
//         double title_body_sim = doc_title_vec.cosine_similarity(current_body_vec) * 
//                                TITLE_BOOST_FACTOR;
        
//         double body_body_sim = doc_body_vec.cosine_similarity(current_body_vec);
        
//         double total_similarity = title_title_sim + body_title_sim + 
//                                  title_body_sim + body_body_sim;
        
//         // Only include documents with non-zero similarity
//         if (total_similarity > 1e-10) {
//             similarity_scores.put(current_doc, total_similarity);
//         }
//     }
    
//     return similarity_scores;
// }