#include <cmath>
#include "document.h"

SearchVector::SearchVector(const Map<std::string, int>& weights) : weights(weights) {}

double SearchVector::cosine_similarity(const SearchVector& other) const {
	Map<std::string, int> union_map;
	List<std::string> our_keys = this->weights.as_pairs().map<std::string>([](std::pair<std::string, int> pair) { return pair.first; });
	for (int i = 0; i < our_keys.size(); i++) {
		std::string key = our_keys[i];
		if (other.weights.has_key(key)) {
			union_map.put(key, this->weights.get(key) * other.weights.get(key));
		}
	}
	auto square_lambda = [](std::pair<std::string, int> pair) { return pair.second * pair.second; };
	auto sum_lambda = [](int accum, int elem) { return accum + elem; };
	int inner_product = union_map.as_pairs().map<int>([](std::pair<std::string, int> pair) { return pair.second; }).reduce<int>(0, sum_lambda);
	double our_len = sqrt(this->weights.as_pairs().map<int>(square_lambda).reduce<int>(0, sum_lambda));
	double other_len = sqrt(other.weights.as_pairs().map<int>(square_lambda).reduce<int>(0, sum_lambda));

	return inner_product / (our_len * other_len);
}

SearchVector SearchVector::operator*(int factor) const {
	const List<std::pair<std::string, int>>& pairs = this->weights.as_pairs();
	Map<std::string, int> copy(this->weights);
	for (int i = 0; i < this->weights.size(); i++) {
		copy.put(pairs[i].first, pairs[i].second * factor);
	}
	return SearchVector(copy);
}

const Map<std::string, int>& SearchVector::get_weights() const {
	return this->weights;
}

std::ostream& operator<<(std::ostream& out, const Document& doc) {
	out << "Document " << doc.id << ", " << doc.title;
	return out;
}

Document::Document(int id, const std::string& title, const Map<std::string, int>& title_frequencies, 
		           const Map<std::string, int>& body_frequencies) : id(id), title(title), 
																	title_frequencies(title_frequencies), 
	                                                                body_frequencies(body_frequencies) {}

int Document::get_id() const {
	return this->id;
}

const std::string& Document::get_title() const {
	return this->title;
}

const Map<std::string, int>& Document::get_title_frequencies() const {
	return this->title_frequencies;
}

const Map<std::string, int>& Document::get_body_frequencies() const {
	return this->body_frequencies;
}

SearchVector Document::to_title_vector(const List<std::string>& stopwords) const {
	Map<std::string, int> copy(this->title_frequencies);
	for (int i = 0; i < stopwords.size(); i++) {
		copy.delete_key(stopwords[i]);
	}
	return SearchVector(copy);
}

SearchVector Document::to_body_vector(const List<std::string>& stopwords) const {
	Map<std::string, int> copy(this->body_frequencies);
	for (int i = 0; i < stopwords.size(); i++) {
		copy.delete_key(stopwords[i]);
	}
	return SearchVector(copy);
}

bool Document::operator==(const Document& other) const {
	return this->title == other.title && (this->body_frequencies == other.body_frequencies)
		&& (this->title_frequencies == other.title_frequencies) && this->id == other.id;
}
