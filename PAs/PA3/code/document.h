#ifndef DOC_H
#define DOC_H
#include <string>
#include <iostream>
#include "map.h"

/**
 * Class representing a search vector.
 *
 * A search vector is an object which maps search keywords into a relative frequency 
 * (or weights).
 */
class SearchVector {
	private:
		Map<std::string, int> weights;
	public:
		/**
		 * Constructs a new SearchVector with the given frequencies / weights.
		 * 
		 * @param weights The weights of the search vector
		 */
		SearchVector(const Map<std::string, int>& weights);
		/**
		 * Calculates the [cosine similarity](https://en.wikipedia.org/wiki/Cosine_similarity) 
		 * between two search vectors.
		 *
		 * In this assignment, the cosine similarity is defined as the dot product between 
		 * the two similarity vectors divided by the product of the magnitude of both similarity 
		 * vectors.
		 *
		 * Given `x_n` to be the `n`th component of a search vector `x`, we define:
		 * - The magnitude of a search vector to be the square root of the sum of all the components;
		 *   that is, `magnitude(x) = sqrt(x_1 ** 2 + x_2 ** 2 + ... + x_n ** 2)`, where `**` is the 
		 *   exponentiation operation.
		 * - The dot product between two search vectors to be the sum of the product of each component;
		 *   that is, `dot(a, b) = a_1 * b_1 + a_2 * b_2 + .. + a_n * b_n`.
		 *
		 * While you cannot index a search vector with an index (since they are both maps), we can consider 
		 * two components to have the same "index" if they map to the same word in the search vector. This 
		 * also means that if a word does not exist in both search vectors, it should not be included in 
		 * the dot product.
		 *
		 * If this is unclear, let's see an example:
		 *
		 * Consider vector `a` to be `{"an": 2, "a": 1}` and vector `b` to be `{"a": 4, "c": 6}`.
		 * 
		 * The dot product of `a` and `b` is then `4 * 1 = 4`. Since the other components (`"a"` and `"c"`)
		 * do not exist in the other vector, they are ignored.
		 * The magnitude of vectors `a` and `b` are then `sqrt(2 ** 2 + 1 ** 2) = sqrt(5)` and 
		 * `sqrt(4 ** 2 + 6 ** 2) = sqrt(52)`.
		 *
		 * The final cosine similarity will then be `4 / (sqrt(5) * sqrt(52))`.
		 *
		 * @param other The other vector to find the cosine similarity between
		 * @return The computed cosine similarity between this vector and the given vector
		 */
		double cosine_similarity(const SearchVector& other) const;

		/**
		 * Allocates a new SearchVector with all the frequencies (or weights) multiplied by the 
		 * given integer factor.
		 *
		 * @param factor The factor to multiply this search vector with
		 * @return A newly allocated search vector, with the weights multiplied
		 */
		SearchVector operator*(int factor) const;
		
		/**
		 * Gets the weights of this search vector.
		 *
		 * @return The underlying weights of this search vector
		 */
		const Map<std::string, int>& get_weights() const;
};

/**
 * Class representing a document which can be searched by the search engine.
 *
 * A document consists of a title and a body. Internally, the words in the title and the body 
 * are stored as a map of word to frequencies. For example, if a document has a title of "a a an" 
 * and a body of "an an a", then the title is stored as `{"a" : 2, "an": 1}` and the body is 
 * stored as `{"a": 1, "an": 2}`.
 *
 * A document can be converted into two search vectors: the "body vector" and the "title vector",
 * which are wrappers around the respective word-to-frequency maps with the support for calculating 
 * the cosine similarity between them.
 */
class Document {
	/**
	 * Prints this document to the given output stream. By default, only prints the ID and the title
	 * in the following format: `"Document {id}, {title}"`.
	 *
	 * Note that `friend` functions are not affected by access modifiers.
	 *
	 * @param out The output stream to print to
	 * @param doc The document to print
	 */
	friend std::ostream& operator<<(std::ostream& out, const Document& doc);

	private:
		int id;
		std::string title;
		Map<std::string, int> title_frequencies;
		Map<std::string, int> body_frequencies;
	public:
		/**
		 * Constructs a Document with the given title and keyword frequencies.
		 *
		 * @param id The document ID; should be allocated by the search engine
		 * @param title The title of the document
		 * @param title_frequencies A map of keywords to occurrences in the title
		 * @param body_frequencies A map of keywords to occurrences in the body
		 */
		Document(int id, const std::string& title, const Map<std::string, int>& title_frequencies, 
				 const Map<std::string, int>& body_frequencies);

		/**
		 * Gets the ID of the document.
		 *
		 * @return The ID of the document
		 */
		int get_id() const;
		/**
		 * Gets the title of the document.
		 *
		 * @return The title of this document
		 */
		const std::string& get_title() const;
		/**
		 * Gets the map containing the keyword frequencies in the document title.
		 *
		 * @return The map containing the keyword frequencies in the document title
		 */
		const Map<std::string, int>& get_title_frequencies() const;
		/**
		 * Gets the map containing the keyword frequencies in the document body.
		 *
		 * @return The map containing the keyword frequencies in the document body
		 */
		const Map<std::string, int>& get_body_frequencies() const;
		
		/**
		 * Converts the title frequencies of the document into a search vector after removing 
		 * the stopwords and their corresponding frequencies. If there are no stopwords, pass an empty List.
		 *
		 * @param stopwords The words to remove from the generated search vector 
		 * @return A search vector representing the title of this document, excluding the given stopwords
		 */
		SearchVector to_title_vector(const List<std::string>& stopwords) const;
		/**
		 * Converts the body frequencies of the document into a search vector after removing 
		 * the stopwords and their corresponding frequencies. If there are no stopwords, pass an empty List.
		 *
		 * @param stopwords The words to remove from the generated search vector 
		 * @return A search vector representing this document, excluding the given stopwords
		 */
		SearchVector to_body_vector(const List<std::string>& stopwords) const;

		/**
		 * Checks if two documents are equal.
		 *
		 * Two documents are equal if all of their fields are equal.
		 *
		 * @param other The document to check
		 * @return True if the documents are equal, false otherwise
		 */
		bool operator==(const Document& other) const;
};
#endif
