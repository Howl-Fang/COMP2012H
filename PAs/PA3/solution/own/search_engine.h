#ifndef SEARCH_ENGINE_H
#define SEARCH_ENGINE_H
#include <string>
#include "document.h"

/**
 * Class representing a search engine. Internally maintains a list of heap-allocated documents which can be 
 * searched with a string query.
 *
 * Documents are loaded dynamically from the given path. As they may be large, they are heap-allocated in this 
 * class and pointers are used to refer to them. This also means that the responsibility of destructing the 
 * documents lie with this class.
 *
 * This class optionally supports the use of "stopwords". Stopwords are words which are too frequent and 
 * should be removed to improve the quality of the search. Once added, the search engine should apply the 
 * stopwords when generating the search vectors for calculating the cosine similarity.
 *
 * This class also supports a limit on the number of search results. If the `max_results` parameter is set
 * to a value which is not -1, the search engine will only return the top `max_results` search results ordered 
 * by similarity score.
 *
 * Documents returned are ranked by their [cosine similarity](https://en.wikipedia.org/wiki/Cosine_similarity)
 * to a given (possibly weighted) string query. To compute the final similarity score, use the following 
 * algorithm:
 *
 * 1. Compute the cosine similarity between the query and the title vector.
 * 2. Multiply this value with the constant `SearchEngine::TITLE_BOOST_FACTOR`. This allows the search engine to 
 *    prioritize title matches over body matches.
 * 3. Add the cosine similarity between the query and the body vector to the previously computed value.
 * 4. This value is the final similarity score between the query and the document.
 *
 * For the precise definition of the cosine similarity measure, please see the `SearchVector` class.
 */
class SearchEngine {
	private:
		List<Document*> docs;
		List<std::string> stopwords;
		int max_results;
	public:
		/**
		 * The title boost factor to boost a title match by.
		 */
		static const double TITLE_BOOST_FACTOR;
		/**
		 * Constructs a search engine which loads documents from the given path and returns a set maximum number 
		 * of results. If an unlimited number of responses is expected, pass `-1` to `max_results`.
		 *
		 * The constructor removes any punctuation and converts all characters into lowercase.
		 * 
		 * @param doc_path The path to the documents
		 * @param max_results The maximum number of results to return; the default is -1 (unlimited)
		 */
		// This function has already been implemented.
		SearchEngine(std::string doc_path, int max_results = -1);
		/**
		 * Destructs the search engine. You should delete all allocated documents.
		 */
		~SearchEngine();

		/**
		 * Installs a set of stopwords into this search engine.
		 *
		 * This overwrites any previously installed stopwords.
		 *
		 * @param stopwords The list of stopwords to install
		 */
		void set_stopwords(const List<std::string>& stopwords);
		/**
		 * Gets the list of installed stopwords.
		 *
		 * @return A list of installed stopwords
		 */
		const List<std::string>& get_stopwords() const;

		/**
		 * Gets the list of document objects parsed by the constructor.
		 *
		 * @return A list of parsed documents
		 */
		const List<Document*>& get_docs() const;


		/**
		 * Searches for documents which match the given query, using the algorithm outlined above. 
 		 * If a search engine does not have any documents, an empty map should be returned. Documents which have 
		 * a similarity of zero should not be included as a search result.
		 *
		 * @param query The query to search with 
		 * @return A Map from document pointers to doubles, showing the similarity score of the given document to 
		 *         the query
		 */
		Map<Document*, double> query(const List<std::string>& query) const;
		/**
		 * Searches for documents which match the given query. The query is represented as a map from query words 
		 * to a integer weight. If the search engine does not have any documents, you should again return an empty 
		 * map. Documents which have a similarity of zero should not be included as a search result.
		 *
		 * @param weighted_query The weighted query to search with 
		 * @return A Map from document pointers to doubles, showing the similarity score of the given document to 
		 *         the query
		 */
		Map<Document*, double> query(const Map<std::string, int>& weighted_query) const;
		/**
		 * Searches for documents which are similar to the given document. To obtain the similarity scores between 
		 * documents, you should sum up the following *four* values per document:
		 *
		 * 1. The cosine similarity between the title vectors (apply `SearchEngine::TITLE_BOOST_FACTOR` to the result 
		 *    multiplicatively twice);
		 * 2. The cosine similarity between the body vector of the first document and the title vector of the second 
		 *    document (apply `SearchEngine::TITLE_BOOST_FACTOR` multiplicatively once);
		 * 3. The cosine similarity between the title vector of the first document and the body vector of the second 
		 *    document (apply `SearchEngine::TITLE_BOOST_FACTOR` multiplicatively once); and 
		 * 4. The cosine similarity between the body vectors.
		 *
		 * You should *not* suggest the document itself as a similar document. Documents which have a similarity of 
		 * zero should not be included as a search result.
		 *
		 * @param doc The document to search for similar documents with
		 * @return A Map from document pointers to doubles, showing the similarity score of the given document to 
		 *         the suggested documents
		 */
		Map<Document*, double> suggest_similar(const Document* doc) const;	
};
#endif
