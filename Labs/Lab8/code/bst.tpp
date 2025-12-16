template <typename T>
Bst<T>* Bst<T>::get_left() {
    return left;
}

template <typename T>
Bst<T>* Bst<T>::get_right() {
    return right;
}

template <typename T>
T Bst<T>::get_val() const {
    return val;
}

template <typename T>
const std::vector<int(*)(const T&, const T&)>& Bst<T>::get_sort_funcs() const {
    return this->sort_funcs;
}
template <typename T>
int Bst<T>::get_size() const {
    int total = 1;
    if (left != nullptr) {
        total += left->get_size();
    }
    if (right != nullptr) {
        total += right->get_size();
    }
    return total;
}

// Write your code here!

template <typename T>
Bst<T>::Bst(const T& val, const std::vector<int (*)(const T&, const T&)>& sort_funcs):
    val(val),
    left(nullptr),
    right(nullptr),
    sort_funcs(sort_funcs)
{}

// template <typename T>
// Bst<T>::Bst(const Bst<T>& other, const std::vector<int (*)(const T&, const T&)>& sort_funcs):
//     sort_funcs(sort_funcs)
// {
//     val = other.val;
//     left = nullptr;
//     right = nullptr;
//     if(other.left != nullptr) left = new Bst(*other.left, sort_funcs);
//     if(other.right != nullptr) right = new Bst(*other.right, sort_funcs);
// }
template <typename T>
Bst<T>::Bst(const Bst<T>& other, const std::vector<int (*)(const T&, const T&)>& sort_funcs):
    sort_funcs(sort_funcs),
    left(nullptr),
    right(nullptr)
{
    val = other.val;
    std::vector<T> all_val = other.get_in_order();
    for(T it: all_val){
        this->add_element(it);
    }
}

template <typename T>
Bst<T>::~Bst(){
    if(left != nullptr){
        delete left;
        left = nullptr;
    }

    if(right != nullptr){
        delete right;
        right = nullptr;
    }
}

template <typename T>
void Bst<T>::add_element(const T& val){
    Bst<T>** cu = nullptr;
    int minus_result;
    for(auto sort : sort_funcs){
        minus_result = sort(this->val, val);
        // minus_result = this->val - val;
        // printf("%d ", minus_result);
        if(minus_result != 0) break;
    }

    if(minus_result == 0) return;
    else if(minus_result > 0) cu = &left;
    else if(minus_result < 0) cu = &right;

    if(*cu == nullptr) *cu = new Bst(val, sort_funcs);
    else (*cu)->add_element(val);
}

template <typename T>
std::vector<T> Bst<T>::get_in_order() const{
    std::vector<T> result;

    if(left != nullptr){
        std::vector<T> left_result = left->get_in_order();
        result.insert(result.end(), left_result.begin(), left_result.end());
    }
    result.emplace_back(val);
    if(right != nullptr){
        std::vector<T> right_result = right->get_in_order();
        result.insert(result.end(), right_result.begin(), right_result.end());
    }

    return result;
}