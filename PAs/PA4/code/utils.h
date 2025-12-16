#include <string>
#include <cstdint>
#include <vector>

/**
 * Converts a vector of bytes to a base64-encoded string.
 *
 * @param vec The bytes to convert into a base64 string
 * 
 * @return The base64-encoded string
 */
std::string to_base64(const std::vector<uint8_t>& vec);

/**
 * Converts a base64-encoded string into a vector of bytes.
 *
 * @param in The base64-encoded string to convert 
 *
 * @return A vector of bytes encoded by this string
 */
std::vector<uint8_t> from_base64(const std::string& in);

/**
 * Computes the cosine similarity between two vectors.
 * Consider all keywords to have weight 1.
 *
 * @param one The first vector to compute the similarity between
 * @param two The second vector to compute the similarity between
 *
 * @return The cosine similarity between the two vectors
 */
double cosine_sim(const std::vector<std::string>& one, const std::vector<std::string>& two);
