#include <string>
#include <iostream>

using namespace std;

// Item class 정의
class Item
{
public:
	Item(): name_(""), price_(0) {}

	Item(const std::string& name, int price) : name_(name), price_(price) {} // 각 멤버 변수 세팅

	const std::string& GetName() const { return name_; }
	int GetPrice() const { return price_; }

	void PrintInfo() const
	{
		cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << endl;
	}

	void Clear()
	{
		name_ = "";
		price_ = 0;
	}

private:
	std::string name_;
	int price_;
};


// Inventory<T> class 정의
template<typename T>
class Inventory
{
public:
	Inventory(int capacity = 10);  // 동적 배열 생성
	~Inventory();                  // 동적 배열 해제

	void AddItem(const T& item);
	void RemoveLastItem();
	int GetSize() const;
	int GetCapacity() const;
	void PrintAllItems() const;

private:
	T* pItems_;
	int capacity_;
	int size_;
};


// 생성자
template<typename T>
Inventory<T>::Inventory(int capacity)
{
	if (capacity <= 0)
	{
		capacity = 1;
	}

	capacity_ = capacity;
	size_ = 0;

	pItems_ = new T[capacity_]; // 동적 배열 생성
}


// 소멸자
template<typename T>
Inventory<T>::~Inventory()
{
	delete[] pItems_;
	pItems_ = nullptr;
}


// 아이템 추가
template<typename T>
void Inventory<T>::AddItem(const T& item)
{
	if (size_ >= capacity_)
	{
		cout << "인벤토리가 꽉 찼습니다!" << endl;
		return;
	}

	pItems_[size_] = item;
	size_++;
}


// 마지막 아이템 제거
template<typename T>
void Inventory<T>::RemoveLastItem()
{
	if (size_ <= 0)
	{
		cout << "인벤토리가 비어있습니다." << endl;
		return;
	}

	size_--;
	pItems_[size_].Clear();
}


// 현재 아이템 개수
template<typename T>
int Inventory<T>::GetSize() const
{
	return size_;
}


// 최대 용량
template<typename T>
int Inventory<T>::GetCapacity() const
{
	return capacity_;
}


// 전체 출력
template<typename T>
void Inventory<T>::PrintAllItems() const
{
	if (size_ == 0)
	{
		cout << "비어있음" << endl;
		return;
	}

	for (int i = 0; i < size_; i++)
	{
		pItems_[i].PrintInfo();
	}
}



int main()
{
	Inventory<Item>* itemInventory = new Inventory<Item>();

	for (int i = 0; i < 11; ++i)
	{
		itemInventory->AddItem(Item("Item" + to_string(i + 1), i * 100));
	}

	itemInventory->PrintAllItems();

	delete itemInventory;

	return 0;
}