#include <cmath>
#include <stdexcept>
#include <algorithm>

#include "utils.h"

char to_base64_char(uint8_t bits) {
	if (bits <= 25) {
		return 'A' + bits;
	} else if (bits <= 51) {
		return 'a' + bits - 26;
	} else if (bits <= 61) {
		return bits - 52 + '0';
	} else if (bits == 62) {
		return '+';
	} else if (bits == 63) {
		return '/';
	} else {
		throw std::invalid_argument("Invalid argument when converting to char!");
	}
}

uint8_t from_base64_char(char c) {
	if (c >= 'A' && c <= 'Z') {
		return c - 'A';
	} else if (c >= 'a' && c <= 'z') {
		return c - 'a' + 26;
	} else if (c >= '0' && c <= '9') {
		return c - '0' + 52;
	} else if (c == '+') {
		return 62;
	} else if (c == '/') {
		return 63;
	} else {
		throw std::invalid_argument("Invalid argument when converting " + std::string(1, c) + " to bits!");
	}
}

// Write your code here!

// seperate `{a,b,c,0}` to `{w,x,y,z}` in-position
void seperate(uint8_t (&sep)[4]){

	sep[3] = sep[2] & 0b00111111;
	sep[2] = (sep[2] >> 6 | sep[1] << 2) & 0b00111111;
	sep[1] = (sep[1] >> 4 | sep[0] << 4) & 0b00111111;
	sep[0] = sep[0] >> 2 & 0b00111111;
}

std::string to_base64(const std::vector<uint8_t>& vec){
	if(vec.empty()) return std::string("");
	std::string result;
	int i, size = vec.size();

	for(i=0; size/3 > i; i++){
		uint8_t sep[4] = {vec[i*3], vec[i*3+1], vec[i*3+2]};
		// sep[]
		seperate(sep);
		for(int j=0; j<4; j++){
			// result.append(1, to_base64_char(sep[i]));
			result += to_base64_char(sep[j]);
		}
	}

	if(size - i*3 == 1){
		uint8_t sep[4] = {vec[i*3]};
		seperate(sep);
		result += to_base64_char(sep[0]);
		result += to_base64_char(sep[1]);
		result += '=';
		result += '=';
	}
	if(size - i*3 == 2){
		uint8_t sep[4] = {vec[i*3], vec[i*3+1]};
		seperate(sep);
		result += to_base64_char(sep[0]);
		result += to_base64_char(sep[1]);
		result += to_base64_char(sep[2]);
		result += '=';
	}

	return result;
}

int size_string_without_padding(const std::string& str){
	int size = str.size();
	// std::string::const_iterator iter = std::prev(str.end());
	std::string::const_reverse_iterator iter = str.crbegin();
	while(*iter == '='){
		size--;
		iter++;
	}
	return size;
}

// combine `{w,x,y,z}` to `{a,b,c,0}` in-position
void combine(uint8_t (&sep)[4]){
	// sep[3] = sep[2] & 0b00111111;
	// sep[2] = sep[2] >> 6 | sep[1] << 2 & 0b00111111;
	// sep[1] = sep[1] >> 4 | sep[0] << 4 & 0b00111111;
	// sep[0] = sep[0] >> 2 & 0b00111111;
	for(int i=0; i<4; i++) sep[i] &= 0b00111111;
	sep[0] = sep[0] << 2 | sep[1] >> 4;
	sep[1] = sep[1] << 4 | sep[2] >> 2;
	sep[2] = sep[2] << 6 | sep[3];
	sep[3] = 0;
}

std::vector<uint8_t> from_base64(const std::string& in){
	if(in.empty()) return std::vector<uint8_t>();
	std::vector<uint8_t> result;
	int i, size = size_string_without_padding(in);

	for(i=0; size/4 > i; i++){
		uint8_t con[4];
		for(int j=0; j<4; j++) con[j] = from_base64_char(in[i*4+j]);
		combine(con);
		result.insert(result.end(), con, con+3); // except the last of `con`
	}
	
	if(size - i*4 != 0){
		int k = size - i*4;
		// uint8_t con[4] = {
		// 	from_base64_char(in[i*4])
		// };
		uint8_t con[4]={0};
		for(int j=0; j<k; j++) con[j] = from_base64_char(in[i*4+j]);
		combine(con);
		
		// // result.insert(result.end(), con, con+(k/3+1)); // 1 or 2 left: add 1 item; 3 left: add 2 item
		// result.insert(result.end(), con, con+3);
		// // for(int j=0; j<2; j++){
		// for(int j=0; j<std::min(2, 4-k); j++){
		// 	if(result.back() == 0) result.pop_back();
		// 	// else break; // does not matter
		// }

		if (k == 2 || k == 1) {
			result.push_back(con[0]);
		} else if (k == 3) {
			result.push_back(con[0]);
			result.push_back(con[1]);
		}
	}

	result.shrink_to_fit();
	return result;
}

// compute length of a string vector in case one string show multiple times.
double length_str_vector(const std::vector<std::string>& vector){
	double length=0;

	for(const std::string& item : vector){
		length += std::count(vector.begin(), vector.end(), item);
	}

	return sqrt(length);
}

double cosine_sim(const std::vector<std::string>& one, const std::vector<std::string>& two){
	double length_one, length_two, inn_prod = 0;
	
	// length_one = sqrt(one.size());
	// length_two = sqrt(two.size()); // not suitable for one string show multiple times
	length_one = length_str_vector(one);
	length_two = length_str_vector(two);
	if(length_one * length_two == 0) return 0;

	for(const std::string& item : one){
		// if(std::find(two.begin(), two.end(), item) != two.end()){
		// 	inn_prod++;
		// }
		inn_prod += std::count(two.begin(), two.end(), item); // solve if a string show mutiple times in `two`
	}

	return inn_prod / (length_one * length_two);
}