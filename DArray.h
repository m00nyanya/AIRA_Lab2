#pragma once
#include <cstdlib>
#include <utility>
#include <new>
#include<cassert>

template<typename T>
class Array final {
private:

	T* data_ = nullptr;
	int size_ = 0;
	int capacity_ = 0;

	static constexpr int kDefaultCapacity = 8;
	static constexpr int kScaleFactor = 2;

	void reallocate(int capacity) {

		T* new_data = static_cast<T*>(std::malloc(sizeof(T) * capacity));
		if (!new_data) {
			throw std::bad_alloc();
		}

		for (int i = 0; i < size_; ++i) {
			new(new_data + i) T(std::move_if_noexcept(data_[i]));
			data_[i].~T();
		}

		std::free(data_);
		data_ = new_data;
		capacity_ = capacity;
	}

public: 

	Array() : Array(kDefaultCapacity) {}
		
	explicit Array(int capacity) : size_(0), capacity_(capacity > 0 ? capacity : kDefaultCapacity) {
		
		data_ = static_cast<T*>(std::malloc(sizeof(T) * capacity_));
		if (!data_) {
			throw std::bad_alloc();
		}
	}

	//копирование 
	Array(const Array& other) : size_(other.size_), capacity_(other.capacity_) {
		
		data_ = static_cast<T*>(std::malloc(sizeof(T) * capacity_));
		if (!data_) {
			throw std::bad_alloc();
		}
		for (int i = 0; i < size_; i++) {
			new(data_ + i) T(other.data_[i]);
		}
	}
	//перемещение
	Array(Array&& other) noexcept : size_(other.size_), capacity_(other.capacity_), data_(other.data_) {
		
		other.data_ = nullptr;
		other.size_ = 0;
		other.capacity_ = 0;
	}

	Array& operator=(Array other) noexcept {
		
		std::swap(data_, other.data_);
		std::swap(size_, other.size_);
		std::swap(capacity_, other.capacity_);
		return *this;
	}

	~Array() {

		for (int i = 0; i < size_; i++) {
			data_[i].~T();
		}
		std::free(data_);
	}

	int insert(const T& value) { return insert(size_, value); }

	int insert(int index, const T& value) {

		assert(index >= 0 && index <= size_);
		T new_value(value);

		if (size_ >= capacity_) {
			int new_capacity = capacity_ == 0 ? 1 : static_cast<int>(capacity_ * kScaleFactor);
			reallocate(new_capacity);
		}

		for (int i = size_; i > index; --i) {
			new (data_ + i) T(std::move_if_noexcept(data_[i - 1]));
			data_[i - 1].~T();
		}

		new(data_ + index) T(std::move(new_value));
		++size_;
		return index;
	}

	void remove(int index) {

		assert(index >= 0 && index < size_);
		data_[index].~T();

		for (int i = index; i < size_ - 1; ++i) {
			new(data_ + i) T(std::move_if_noexcept(data_[i + 1]));
			data_[i + 1].~T();
		}

		--size_;

	}

	const T& operator[](int index) const{
		assert(index >= 0 && index < size_);
		return data_[index];
	}
	T& operator[](int index) {
		assert(index >= 0 && index < size_);
		return data_[index];
	}

	int size() const {
		return size_;
	}

	class Iterator {
	private:

		Array<T>* array_;
		int index_;
		int step_;

	public:

		Iterator(Array<T>* array, int index, int step) : array_(array), index_(index), step_(step) {}

		const T& get() const {
			assert(hasNext());
			return (*array_)[index_];
		}
		void set(const T& value) {
			assert(hasNext());
			(*array_)[index_] = value;
		}

		void next() {
			index_ += step_;
		}
		bool hasNext() const {
			return index_ >= 0 && index_ < array_->size_;
		}
	};
	class ConstIterator {
	private:

		const Array<T>* array_;
		int index_;
		int step_;

	public:

		ConstIterator(const Array<T>* array, int index, int step) : array_(array), index_(index), step_(step) {}

		const T& get() const {
			assert(hasNext());
			return (*array_)[index_];
		}

		void next() {
			index_ += step_;
		}
		bool hasNext() const {
			return index_ >= 0 && index_ < array_->size_;
		}
	};

	Iterator iterator() {
		return Iterator(this, 0, 1);
	}

	ConstIterator iterator() const {
		return ConstIterator(this, 0, 1);
	}

	Iterator reverseIterator() {
		return Iterator(this, size_ - 1, -1);
	}

	ConstIterator reverseIterator() const {
		return ConstIterator(this, size_ - 1, -1);
	}

};

