#include <cmath>
#include "document.h"

// Write your code here!

SearchVector::SearchVector(const Map<std::string, int>& weights):
     weights(weights)
{}

double SearchVector::cosine_similarity(const SearchVector& other) const{

     List<std::pair<std::string, int>> List0 = this->weights.as_pairs();
     List<std::pair<std::string, int>> List1 = other.weights.as_pairs();
     // convert is necessary, otherwise going through Map is impossable

     double cosValue = 0, mod0 = 0, mod1 = 0;
     for(int i=0; i<List0.size(); i++){
          if(other.weights.has_key(List0[i].first)){ // cos value
               cosValue += List0[i].second * other.weights.get(List0[i].first);
          }

          mod0 += pow(List0[i].second, 2);
     }
     mod0 = sqrt(mod0);
     
     for(int i=0; i<List1.size(); i++){
          mod1 += pow(List1[i].second, 2);
     }
     mod1 = sqrt(mod1);

     if(mod0 * mod1 == 0) return 0.;
     return cosValue / (mod0 * mod1);
}

SearchVector SearchVector::operator*(int factor) const{
     List<std::pair<std::string, int>> theList = this->weights.as_pairs();
     Map<std::string, int> newMap;
     // List<std::pair<std::string, int>> List2 = other.weights.as_pairs();
     for(int i=0; i<theList.size(); i++){
          newMap.put(theList[i].first, theList[i].second * factor);
     }
     
     // SearchVector* newVec = new SearchVector(newMap);
     // return *newVec;
     return SearchVector(newMap);
}

const Map<std::string, int>& SearchVector::get_weights() const{
     return weights;
}

std::ostream& operator<<(std::ostream &out, const Document &doc){
     // out << "Document " << doc.id << ", " << doc.title << std::endl;
     out << "Document " << doc.id << ", " << doc.title;
     return out;
}

Document::Document(int id, const std::string& title,
                   const Map<std::string, int>& title_frequencies,
                   const Map<std::string, int>& body_frequencies):
     id(id),
     title(title),
     title_frequencies(title_frequencies),
     body_frequencies(body_frequencies)
{}

int Document::get_id() const{
     return id;
}

const std::string& Document::get_title() const{
     return title;
}

const Map<std::string, int>& Document::get_title_frequencies() const{
     return title_frequencies;
}

const Map<std::string, int>& Document::get_body_frequencies() const{
     return body_frequencies;
}

SearchVector to_Vector(const List<std::string>& stopwords, Map<std::string, int> frequencies){
     // if(stopwords.size() <= 0) return SearchVector(Map<std::string, int>());
     // doubt whether this is needed
     // std::cout << "q0-1" << std::endl;
          
     Map<std::string, int> newFreq = frequencies;
          
     for(int i=0; i<stopwords.size(); i++){
          newFreq.delete_key(stopwords[i]);
     }
          
     // std::cout << "q0-2" << std::endl;
     // return SearchVector(title_frequencies);
     return SearchVector(newFreq);
}

SearchVector Document::to_title_vector(const List<std::string>& stopwords) const{
     // if(stopwords.size() <= 0) return SearchVector(Map<std::string, int>());
     
     // Map<std::string, int> newFreq = title_frequencies;
     
     // for(int i=0; i<stopwords.size(); i++){
     //      newFreq.delete_key(stopwords[i]);
     // }
     
     // return SearchVector(newFreq);
     return to_Vector(stopwords, title_frequencies);
}

SearchVector Document::to_body_vector(const List<std::string>& stopwords) const{
     // if(stopwords.size() <= 0) return SearchVector(Map<std::string, int>());

     // Map<std::string, int> newFreq = body_frequencies;

     // for(int i=0; i<stopwords.size(); i++){
     //      newFreq.delete_key(stopwords[i]);
     // }

     // return SearchVector(newFreq);

     return to_Vector(stopwords, body_frequencies);
}

bool Document::operator==(const Document& other) const{
     if(id != other.id) return false;
     if(title != other.title) return false;
     if(!(title_frequencies == other.title_frequencies)) return false;
     if(!(body_frequencies == other.body_frequencies)) return false;
     return true;
}