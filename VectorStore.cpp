#include "VectorStore.h"

// ----------------- ArrayList Implementation -----------------

template <class T>
ArrayList<T>::ArrayList(int initCapacity) {
    //hàm constructor
    // TODO
    if(initCapacity <= 0) initCapacity = 10;
    capacity = initCapacity;
    data = new T[capacity];
    count = 0;
}

template <class T>
ArrayList<T>::ArrayList(const ArrayList<T>& other) {
    //copy constructor - deep copy
    // TODO
    capacity = other.capacity;
    count = other.count;
    data = new T[capacity];
    for(int i = 0; i < count; i++){
        data[i] = other.data[i];
    }
}   

template <class T>
ArrayList<T>::~ArrayList() {
    // TODO
    delete[] data;
}

// TODO: implement other methods of ArrayList
template <class T>
void ArrayList<T>::ensureCapacity(int cap){
    if(cap <= capacity) return;
    int newCap = capacity;
    while(newCap < cap){
        //lặp đến khi newcap lớn hơn cap để chứa để số lượng phần tử
        newCap = newCap*1.5;
    }
    T* newdata = new T[newCap];
    for(int i = 0; i < count; i++){
        newdata[i] = data[i];
    }
    //giải phóng data để lưu mảng mới
    delete[] data;
    data = newdata;
    capacity = newCap;
}
template <class T>
ArrayList<T>& ArrayList<T>::operator=(const ArrayList<T>& other){
    //deep copy
    if(this == &other) return *this;
    delete[] data;
     capacity = other.capacity;
     count = other.count;
     data = new T[capacity];
     for(int i = 0; i < count; i++){
        data[i] = other.data[i];
     }
     return *this;
}
template <class T>
void ArrayList<T>::add(T e){
    //thêm ptu vào cuối mảng
    ensureCapacity(count + 1); 
    data[count++] = e;
}
template <class T>
void ArrayList<T>::add(int index, T e){
    //thêm ptu vào vị trí index, lùi các ptu sau 
    if(index < 0 || index > count) throw out_of_range("Index is invalid!");
    ensureCapacity(count + 1);
    for(int i = count - 1; i >= index; i--){
        data[i + 1] = data[i];
    }
    data[index] = e;
    ++count;
}
template <class T>
T ArrayList<T>::removeAt(int index){
    if(index < 0 || index >= count) throw out_of_range("Index is invalid!");
    T temp = data[index];
    for(int i = index; i < count - 1; i++){
        data[i] = data[i+1];    
    }
    count--;
    return temp;
}
template <class T>
bool ArrayList<T>::empty() const{
    return (count == 0);
}
template <class T>
int ArrayList<T>::size() const{
    return count;
}
template <class T>
void ArrayList<T>::clear(){
    delete[] data;
    capacity = 10;
    data = new T[capacity];
    count = 0;
}
template <class T>
T& ArrayList<T>::get(int index){
    if(index < 0 || index >= count) throw out_of_range("Index is invalid!");
    return data[index];
}
template<class T>
const T& ArrayList<T>::get(int index) const {  // overload const
    if (index < 0 || index >= count) throw out_of_range("Index is invalid!");
    return data[index];
}
template <class T>
void ArrayList<T>::set(int index, T e){
    if(index < 0 || index >= count) throw out_of_range("Index is invalid!");
    data[index] = e;
}
template <class T>
int ArrayList<T>::indexOf(T item) const{
    for(int i = 0; i < count; i++){
        if(data[i] == item) return i;
    }
    return -1;
}
template <class T>
bool ArrayList<T>::contains(T item) const{
    return (indexOf(item) != -1);
}
template <class T>
string ArrayList<T>::toString(string(*item2str)(T&)) const {
    stringstream ss;
    ss <<"[";
    for(int i = 0; i < count; i++){
        if(i > 0) ss << ", ";
        if(item2str) {
            T temp = data[i]; 
            ss << item2str(temp);
        } else{
            ss << data[i];
        }
    }
    ss << "]";
    return ss.str();
}
template <class T>
typename ArrayList<T>::Iterator ArrayList<T>::begin(){
    return Iterator(this, 0);
}
template <class T>
typename ArrayList<T>::Iterator ArrayList<T>::end(){
    return Iterator(this, count);
}


// ----------------- Iterator of ArrayList Implementation -----------------
template <class T>
ArrayList<T>::Iterator::Iterator(ArrayList<T>* pList, int index) {
    //Khởi tạo iterator trỏ vào mảng pList tại vị trí index.
    // TODO
    this->pList = pList;
    this->cursor = index;
    if(pList == nullptr){
        if(index != 0) throw out_of_range("Index is invalid!");
    } else {
        if(index < 0 || index > pList->count) throw out_of_range("Index is invalid!");
    }
}
// TODO: implement other methods of ArrayList::Iterator
template <class T>
typename ArrayList<T>::Iterator& ArrayList<T>::Iterator::operator=(const Iterator& other){
    //phép gán
    pList = other.pList;
    cursor = other.cursor;
    return *this;
}
template <class T>
T& ArrayList<T>::Iterator::operator*(){
    if(pList == nullptr || cursor < 0 || cursor >= pList->count) throw out_of_range("Iterator is out of range!");
    return pList->data[cursor];
}
template <class T>
bool ArrayList<T>::Iterator::operator!=(const Iterator& other) const{
    if(pList != other.pList || cursor != other.cursor) return 1;
    return 0;
}
template <class T>
typename ArrayList<T>::Iterator& ArrayList<T>::Iterator::operator++(){
    if(pList == nullptr) throw out_of_range("Iterator cannot advance past end!");
    if(cursor == pList->count) throw out_of_range("Iterator cannot advance past end!");
    ++cursor;
    return *this; 
}
template <class T>
typename ArrayList<T>::Iterator ArrayList<T>::Iterator::operator++(int) {
    Iterator tmp = *this;
    ++(*this);
    return tmp;
}
template <class T>
typename ArrayList<T>::Iterator& ArrayList<T>::Iterator::operator--(){
    if(pList == nullptr) throw out_of_range("Iterator cannot move before begin!");
    if(cursor == pList->count){
        //at end() -> move to the last element if exists
        if(pList->count == 0) throw out_of_range("Iterator cannot move before begin!");
        cursor = pList->count -1;
    } else{
        if(cursor == 0) throw out_of_range("Iterator cannot move before begin!");
        -- cursor;
    }
    return *this;
}
template <class T>
typename ArrayList<T>::Iterator ArrayList<T>::Iterator::operator--(int){
    Iterator tam = *this;
    --(*this); //gọi prefix để giảm iterator thật nên trong đó đã bao gồm ngoại lệ -> ko cần repeat lại
    return tam;
}

// ----------------- SinglyLinkedList Implementation -----------------
template <class T>
SinglyLinkedList<T>::SinglyLinkedList() {
    // TODO
    head = nullptr;
    tail = nullptr;
    count = 0;
}   

template <class T>
SinglyLinkedList<T>::~SinglyLinkedList() {
    // TODO
    clear();
}   

// TODO: implement other methods of SinglyLinkedList
template <class T>
void SinglyLinkedList<T>::add(T e){
    node newNode = new Node(e);
    if(!head) head = tail = newNode;
    else{
        tail->next = newNode;
        tail = newNode;
    }
    ++count;
}
template <class T>
void SinglyLinkedList<T>::add(int index, T e){
    if(index < 0 || index > count) throw out_of_range("Index is invalid!");
    node newNode = new Node(e);
    if(index == 0){
        newNode->next = head;
        head = newNode;
        if(count == 0) tail = newNode;
    } else {
        node prev = head; 
        for(int i = 0; i < index - 1; ++i) prev = prev->next;
        //sau vòng lặp prev đang trỏ tới node liền trước index
        newNode->next = prev->next; //prev->next là node ở vtri index
        prev->next = newNode;
        if(newNode->next == nullptr) tail = newNode;
    }
    ++count;
}
template <class T>
T SinglyLinkedList<T>::removeAt(int index){
    if(index < 0 || index >= count) throw out_of_range("Index is invalid!");
    node tam;
    if(index == 0){
        tam = head;
        head = head->next;
        if(!head) tail = nullptr;
    } else {
        node prev = head;
        for(int i = 0; i < index -1; ++i) prev = prev->next;
        tam = prev->next;
        prev->next = tam->next;
        if(tam == tail) tail = prev;
    }
    T giatri = tam->data;
    delete tam;
    --count;
    return giatri;
}
template <class T>
bool SinglyLinkedList<T>::removeItem(T item){
    if(!head) return false;
    if(head->data == item){
        node tam = head;
        head = head->next;
        if(!head) tail = nullptr;
        delete tam;
        --count;
        return true;
    }
    node prev = head;
    while(prev->next && !(prev->next->data == item)) prev = prev->next;
    if(!prev->next) return false;
    node tam = prev->next;
    prev->next = tam->next;
    if(tam == tail) tail = prev;
    delete tam;
    --count;
    return true;
}
template <class T>
bool SinglyLinkedList<T>::empty() const{
    return (count == 0);
}
template <class T>
int SinglyLinkedList<T>::size() const{
    return count;
}
template <class T>
void SinglyLinkedList<T>::clear(){
    node current = head;
    while(current){
        node temp = current;
        current = current->next;
        delete temp;
    }
    head = tail = nullptr;
    count = 0;
}
template <class T>
T& SinglyLinkedList<T>::get(int index){
    if(index < 0 || index >= count) throw out_of_range("Index is invalid!");
    node cur = head;
    for(int i = 0; i < index; ++i){
        cur = cur->next;
    }
    //kết thúc vòng lặp thì cur đang ở vị trí index
    return cur->data;
}
template <class T>
int SinglyLinkedList<T>::indexOf(T item) const{
    node cur = head;
    int idx = 0;
    while(cur){
        if(cur->data == item) return idx;
        cur = cur->next;
        ++idx;
    }
    return -1;
}
template <class T>
bool SinglyLinkedList<T>::contains(T item) const{
    int idx;
    idx = indexOf(item);
    if(idx != -1) return true;
    return false;
}
template <class T>
string SinglyLinkedList<T>::toString(string (*item2str)(T&)) const{
    stringstream ss;
    node cur = head;
    while (cur)
    {
        if(item2str){
            T temp = cur->data;
            ss<<"["<<item2str(temp) << "]";
        } else{
            ss << "[" <<cur->data<<"]";
        }
        if(cur->next) ss<<"->";
        cur = cur->next;
    }
    return ss.str();
    
}
template<class T>
typename SinglyLinkedList<T>::Iterator SinglyLinkedList<T>::begin(){
    return Iterator(head);
}
template<class T>
typename SinglyLinkedList<T>::Iterator SinglyLinkedList<T>::end(){
    return Iterator(nullptr);
}

template<class T>
typename SinglyLinkedList<T>::Iterator SinglyLinkedList<T>::begin() const {
    return Iterator(head);
}

template<class T>
typename SinglyLinkedList<T>::Iterator SinglyLinkedList<T>::end() const {
    return Iterator(nullptr);
}

// ----------------- Iterator of SinglyLinkedList Implementation -----------------
template <class T>
SinglyLinkedList<T>::Iterator::Iterator(Node* node) : current(node){
    // TODO
}   

// TODO: implement other methods of SinglyLinkedList::Iterator
template<class T>
typename SinglyLinkedList<T>::Iterator& SinglyLinkedList<T>::Iterator::operator=(const Iterator& other){
    if(this != &other) current = other.current;
    return *this;
}

template<class T>
T& SinglyLinkedList<T>::Iterator::operator*() {
    if(current == nullptr) throw out_of_range("Iterator is out of range!") ;
    return current->data;
}

template<class T>
bool SinglyLinkedList<T>::Iterator::operator!=(const Iterator& other) const{
    return (current != other.current);
}

template<class T>
typename SinglyLinkedList<T>:: Iterator& SinglyLinkedList<T>::Iterator::operator++(){
    //prefix
    if(current == nullptr) throw out_of_range("Iterator cannot advance past end!");
    current = current->next;
    return *this;
}
template<class T>
typename SinglyLinkedList<T>:: Iterator SinglyLinkedList<T>:: Iterator::operator++(int){
    //postfix
    Iterator temp = *this;
    //gọi lại prefix;
    ++(*this);
    return temp;
}



// ----------------- VectorStore Implementation -----------------

VectorStore::VectorStore(int dimension, EmbedFn embeddingFunction ):dimension(dimension), count(0), embeddingFunction(embeddingFunction) {
    // TODO

}

VectorStore::~VectorStore() {
    // TODO
    clear();
}
VectorStore::VectorRecord::VectorRecord(int id, const std::string& name, SinglyLinkedList<float>* vec) {
    // code khởi tạo
    this->id = id;
    this->rawText = name;
    this->rawLength = (int)name.size();
    this->vector = vec;
}

// TODO: implement other methods of VectorStore
int VectorStore::size() const {return count;}
bool VectorStore::empty() const {return count == 0;}
void VectorStore::clear() {
    for(int i = 0; i < records.size(); ++i){
        delete records.get(i)->vector;
        delete records.get(i);
    }
    records.clear();
    count = 0;
}
SinglyLinkedList<float>* VectorStore::preprocessing(string rawText){
    if (!embeddingFunction)
        throw invalid_metric("Embedding function not set!");

    SinglyLinkedList<float>* vec = embeddingFunction(rawText);
    if (!vec)
        throw invalid_metric("Embedding function returned null!");

    // Chuẩn hóa độ dài vector theo dimension
    if (vec->size() > dimension) {
        // cắt bớt phần thừa
        while (vec->size() > dimension) vec->removeAt(vec->size() - 1);
    } else if (vec->size() < dimension) {
        // pad 0.0
        while (vec->size() < dimension) vec->add(0.0f);
    }
    return vec;
}
void VectorStore::addText(string rawText) {
    SinglyLinkedList<float>* vec = preprocessing(rawText);
    VectorRecord* rec = new VectorRecord(++count, rawText, vec);
    records.add(rec);
    
}
SinglyLinkedList<float>& VectorStore::getVector(int index) {
    if(index < 0 || index >= records.size()) throw out_of_range("Index is invalid!");
    return *(records.get(index)->vector);
}
string VectorStore::getRawText(int index) const{
    if(index < 0 || index >= records.size()) throw out_of_range("Index is invalid!");
    return records.get(index)->rawText;
}
int VectorStore::getId(int index) const{
    if(index < 0 || index >= records.size()) throw out_of_range("Index is invalid!");
    return records.get(index)->id;
    
}
bool VectorStore::removeAt(int index) {
    if(index < 0 || index >= records.size()) throw  out_of_range("Index is invalid!");
    VectorRecord* temp = records.removeAt(index);
    delete temp->vector;
    delete temp;
    --count;
    return true;
}
bool VectorStore::updateText(int index, string newRawText) {
    if(index < 0 || index >= records.size()) throw out_of_range("Index is invalid!");
    SinglyLinkedList<float>* vector = preprocessing(newRawText);
    VectorRecord* temp = records.get(index);
    delete temp->vector;
    temp->vector = vector; // gán vector mới
    temp->rawText = newRawText;
    temp->rawLength = (int)newRawText.size();
    return true;
}
void VectorStore::setEmbeddingFunction(EmbedFn newEmF){
    embeddingFunction = newEmF;
}
void VectorStore::forEach(void (*action)(SinglyLinkedList<float>&, int, string&)){
    for(int i = 0; i < records.size(); ++i){
        VectorRecord* record = records.get(i);
        action(*(record->vector), record->id, record->rawText);
    }
}
double VectorStore::cosineSimilarity(const SinglyLinkedList<float>& v1, const SinglyLinkedList<float>& v2) const{
    double dot = 0.0;
    double bpA = 0.0, bpB = 0.0;
    auto it1 = v1.begin();
    auto it2 = v2.begin();
    for(; it1 != v1.end() && it2 != v2.end(); ++it1, ++it2){
        dot += (*it1) * (*it2);
        bpA += (*it1) * (*it1);
        bpB += (*it2) * (*it2);
    }
    if(bpA == 0 || bpB == 0) return 0.0;
    return (dot / (sqrt(bpA) * sqrt(bpB)));
}
double VectorStore::l1Distance(const SinglyLinkedList<float>& v1, const SinglyLinkedList<float>& v2) const{
    double sum = 0.0;
    auto it1 = v1.begin();
    auto it2 = v2.begin();
    for(; it1 != v1.end() && it2 != v2.end(); ++it1, ++it2) {
        sum += fabs(*it1 - *it2);
    }
    return sum;
}
double VectorStore::l2Distance(const SinglyLinkedList<float>& v1, const SinglyLinkedList<float>& v2) const {
    double sum2D = 0.0;
    auto it1 = v1.begin();
    auto it2 = v2.begin();
    for(; it1 != v1.end() && it2 != v2.end(); ++it1, ++it2){
        sum2D += (*it1 - *it2) * (*it1 - *it2);
    }
    return sqrt(sum2D);
}
int VectorStore::findNearest(const SinglyLinkedList<float>& query, const string& metric) const {
    int bestIdx = -1;
    double bestScore;
    if(metric == "cosine"){
        bestScore = -1e18;
    } else if(metric == "euclidean" || metric == "manhattan") {
        bestScore = 1e18;
    } else {
        throw invalid_metric("metric_error");
    }
    for(int i = 0; i < records.size(); ++i) {
        const SinglyLinkedList<float>& vector = *(records.get(i)->vector);
        double score = 0.0;
        if(metric == "cosine") score = cosineSimilarity(query, vector);
        else if(metric == "euclidean") score = l2Distance(query, vector);
        else if(metric == "manhattan") score = l1Distance(query, vector);

        bool better = (metric == "cosine") ? (score > bestScore) : (score < bestScore);
        if(better) {
            bestScore = score;
            bestIdx = i;
        }
    }
    //return bestIdx;
    return records.get(bestIdx)->id;
}
int* VectorStore::topKNearest(const SinglyLinkedList<float>& query, int k, const string& metric) const {
    int n = records.size();
    if (k <= 0 || k > n) throw invalid_k_value();
    if (metric != "cosine" && metric != "euclidean" && metric != "manhattan")
        throw invalid_metric("metric_error");

    ArrayList<ScoreIndex> scores;
    for (int i = 0; i < n; ++i) {
        const SinglyLinkedList<float>& v = *(records.get(i)->vector);
        double score = 0.0;
        if (metric == "cosine") score = cosineSimilarity(query, v);
        else if (metric == "euclidean") score = l2Distance(query, v);
        else if (metric == "manhattan") score = l1Distance(query, v);
        scores.add(ScoreIndex(score, i));
    }

    bool descending = (metric == "cosine");
    if(scores.size() > 0){
        mergerSort(scores, 0, scores.size() - 1, descending);
    }
    int* result = new int[k];
    for (int i = 0; i < k; ++i)
        //result[i] = scores.get(i).index;
        result[i] = records.get(scores.get(i).index)->id;
    return result;
}
void VectorStore::merge(ArrayList<ScoreIndex>& arr, int trai, int giua, int phai, bool descending) const{
    int n1 = giua - trai + 1;
    int n2 = phai - giua;
    //tạo mảng tạm
    ArrayList<ScoreIndex> L;
    ArrayList<ScoreIndex> R;
    //copy dữ liệu sang mảng tạm
    for(int i = 0; i < n1; i++){
        L.add(arr.get(trai+i));
    }
    for (int j = 0; j < n2; j++)
    {
        R.add(arr.get(giua + 1 + j));
    }
    int i = 0, j = 0, k = trai;
    while(i < n1 && j < n2){
        if(descending){
            //cosine: lơn hơn tốt hơn (sắp xếp giảm dần)
            if(L.get(i).score >= R.get(j).score){
                arr.set(k, L.get(i));
                i++;
            } else{
                arr.set(k, R.get(j));
                j++;
            }
        } else{
            //khoảng cách: nhỏ hơn tốt hơn(sắp xếp tăng dần)
            if(L.get(i).score <= R.get(j).score){
                arr.set(k, L.get(i));
                i++;
            } else{
                arr.set(k, R.get(j));
                j++;
            }
        }
        k++;
    }
    //copy các phần tử còn lại của L
    while(i < n1){
        arr.set(k, L.get(i));
        i++; k++;
    }
    //copy các phần tử còn lại của R
    while (j < n2)
    {
        arr.set(k, R.get(j));
        j++; k++;
    }  
}
void VectorStore::mergerSort(ArrayList<ScoreIndex>& arr, int trai, int phai, bool descending) const{
    if(trai < phai){
        int giua = trai + (phai - trai)/2;
        //sắp xếp nữa đầu và nữa sau
        mergerSort(arr, trai, giua, descending);
        mergerSort(arr, giua + 1, phai, descending);
        //merge hai nữa đã sắp xếp
        merge(arr, trai, giua, phai, descending);
    }
}
// Explicit template instantiation for char, string, int, double, float, and Point

template class ArrayList<char>;
template class ArrayList<string>;
template class ArrayList<int>;
template class ArrayList<double>;
template class ArrayList<float>;
template class ArrayList<Point>;

template class SinglyLinkedList<char>;
template class SinglyLinkedList<string>;
template class SinglyLinkedList<int>;
template class SinglyLinkedList<double>;
template class SinglyLinkedList<float>;
template class SinglyLinkedList<Point>;
