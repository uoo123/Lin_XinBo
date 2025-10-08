namespace custom {
template <typename T> class Vector {
private:
  T *data;
  unsigned capacity;
  unsigned size_;
  void expansion(unsigned new_capacity);

public:
  Vector();
  ~Vector();
  void push_back(T &val);
  void pop_back();
  unsigned size();
  bool empty();
  T &operator[](unsigned index);
};
template <typename T>
Vector<T>::Vector() : data(nullptr), capacity(0), size_(0) {}
template <typename T> Vector<T>::~Vector() {
  delete[] data;
  return;
}
template <typename T> void Vector<T>::expansion(unsigned new_capacity) {
  T *new_data = new T[new_capacity];
  for (unsigned i = 1; i <= size_; i++) {
    new_data[i - 1] = data[i - 1];
  }
  delete[] data;
  data = new_data;
  capacity = new_capacity;
  return;
}
template <typename T> void Vector<T>::push_back(T &val) {
  if (capacity <= size_) {
    unsigned new_capacity = capacity == 0 ? 1 : capacity * 2;
    expansion(new_capacity);
  }
  data[size_] = val;
  size_++;
  return;
}
template <typename T> void Vector<T>::pop_back() {
  if (size_ > 0) {
    size_--;
  }
  return;
}
template <typename T> unsigned Vector<T>::size() { return size_; }
template <typename T> bool Vector<T>::empty() { return size_ == 0; }
template <typename T> T &Vector<T>::operator[](unsigned index) {
  return data[index];
}

} // namespace custom