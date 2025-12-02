#include<iostream>
#include<vector>
#include<time.h>
using std::cout;
using std::vector;

static void* systemalloc(size_t pages) {
	void* ptr = malloc(pages<<13);
	if(ptr == nullptr) {
		throw std::bad_alloc();
	}
	return ptr;
}

template<class T>
class FixedLengthMempool {
	private:
		char* _memory=nullptr;
		void* _freelist=nullptr;
		size_t _remainbytes = 0;
    public:
		T* allocate() {
			T* obj = nullptr;
			if (_freelist) {
				void* next = *(void**)_freelist;
				obj = (T*)_freelist;
				_freelist = next;
			}
			else {
				if (_remainbytes < sizeof(T)) {
					_remainbytes = 128 * 1024;
					_memory = (char*)systemalloc(_remainbytes >> 13);
					if (_memory == nullptr) {
						throw std::bad_alloc();
					}
				}
				obj = (T*)_memory;
				size_t obj_size = sizeof(T) < sizeof(void*) ? sizeof(void*) : sizeof(T);
				_memory += obj_size;
				_remainbytes -= obj_size;
			}
			new(obj) T();
			return obj;
		}

		void Delete(T*obj) {
				obj->~T();
				*(void**)obj = _freelist;
				_freelist = obj;
			}

		};

