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

SearchEngine::~SearchEngine() {
	for (int i = 0; i < docs.size(); i++) {
		delete docs[i];
	}
}

void SearchEngine::set_stopwords(const List<std::string>& stopwords) {
	this->stopwords = stopwords;
}

const List<std::string>& SearchEngine::get_stopwords() const {
	return this->stopwords;
}

const List<Document*>& SearchEngine::get_docs() const {
	return this->docs;
}

Map<Document*, double> SearchEngine::query(const List<std::string>& query_) const {
	return query(Map<std::string, int>(query_.map<std::pair<std::string, int>>([](std::string word) { return std::pair<std::string, int>(word, 1); })));
}

Map<Document*, double> SearchEngine::query(const Map<std::string, int>& weighted_query) const {
	SearchVector query(weighted_query);
	Map<Document*, double> results;
	for (int i = 0; i < docs.size(); i++) {
		double score = docs[i]->to_title_vector(this->stopwords).cosine_similarity(query);
		score *= SearchEngine::TITLE_BOOST_FACTOR;
		score += docs[i]->to_body_vector(this->stopwords).cosine_similarity(query);
		if (score != 0) {
			results.put(docs[i], score);
		}
	}
	List<std::pair<Document*, double>> sorted = results.as_pairs().sort([](std::pair<Document*, double> left, std::pair<Document*, double> right) {
		if (left.second == right.second) {
			return 0;
		} else if (left.second > right.second) {
			return -1;
		} else {
			return 1;
		}
	});
	if (this->max_results != -1) {
		return Map<Document*, double>(sorted.limit(this->max_results));
	}
	return Map<Document*, double>(sorted);
}

Map<Document*, double> SearchEngine::suggest_similar(const Document* doc) const {
	SearchVector doc_title = doc->to_title_vector(this->stopwords);
	SearchVector doc_body = doc->to_body_vector(this->stopwords);
	Map<Document*, double> results;
	for (int i = 0; i < docs.size(); i++) {
		if (!(*doc == *docs[i])) {
			SearchVector cur_title = docs[i]->to_title_vector(this->stopwords);
			SearchVector cur_body = docs[i]->to_body_vector(this->stopwords);
			double score = cur_title.cosine_similarity(doc_title);
			score *= SearchEngine::TITLE_BOOST_FACTOR;
			score *= SearchEngine::TITLE_BOOST_FACTOR;

			double title_body = cur_title.cosine_similarity(doc_body);
			score += (title_body * SearchEngine::TITLE_BOOST_FACTOR);
			
			double body_title = cur_body.cosine_similarity(doc_title);
			score += (body_title * SearchEngine::TITLE_BOOST_FACTOR);

			double body_body = cur_body.cosine_similarity(doc_body);
			score += body_body;

			if (score != 0) {
				results.put(docs[i], score);
			}
		}
	}
	List<std::pair<Document*, double>> sorted = results.as_pairs().sort([](std::pair<Document*, double> left, std::pair<Document*, double> right) {
		if (left.second == right.second) {
			return 0;
		} else if (left.second > right.second) {
			return -1;
		} else {
			return 1;
		}
	});
	if (this->max_results != -1) {
		return Map<Document*, double>(sorted.limit(this->max_results));
	}
	return Map<Document*, double>(sorted);
}
