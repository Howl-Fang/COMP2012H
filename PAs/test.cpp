#include<iostream>
#include<string>
#include<list>

using namespace std;

// int main(){
//      string a = "Test\0Cpp\0on\0VS\0code\0on\0mac";
//      char b = 7;
//      cout << a << endl;
//      cout << b << endl;

//      return 0;
// }

// int main(){
//      int a = 5;
//      int *b = &a;
//      int &c = a;
//      cout << c << ' ' << *b << endl;
//      a=6;
//      cout << c << ' ' << *b << endl;
// }

// void sub(int* sss, int len){
//      for(int i=0; i<len; i++){
//           cout << sss[i] << endl;
//      }
// }

// int main(){
//      int a[3] = {1,5,10};
//      sub(a, 3);
// }

// int main(){
//      std::list<int> q;
//      for(int i=1; i<=10; i++){
//           q.push_back(i);
//      }
//      cout << *q.begin() << " " << *q.end() << endl;
// }

class AA{
     protected:
          int a;
     public:
          int get_q(){
               return a;
          }
          AA(const int a = 5): a(a){
               cout << "AA init" << endl;
          }
};

class BB: public AA{
     protected:
          int b;
     public:
          int get_b(){
               return b;
          }
          BB(const int a = 0, const int b = 1): AA(a), b(b){
               cout << "BBAA init" << endl;
          }
          void QQ(){
               cout << "BB:" << b << " " << a << endl;
          }
};

class CC: public AA{
     protected:
          int c;
     public:
          int get_b(){
               return c;
          }
          CC(const int a = 100, const int c = 101): AA(a), c(c){
               cout << "CCAA init" << endl;
          }
          void QQ(){
               cout << "CC:" << c << " " << a << endl;
          }
};

class DD: private BB, private CC{
     public:
          DD(int a=-1, int b=-2, int c=-3): BB(a, b), CC(a, c){
               cout << "DD init" << endl;
          }
          // void QQ(): BB::QQ(){}
          using BB::QQ;
};

int main(){
     DD z;
     z.QQ();
     uint8_t a = 0b10010010;
     cout << (int)a << endl;
     return 0;
}