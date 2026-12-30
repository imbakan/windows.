
#pragma once

typedef struct NODE NODE;

struct NODE
{
	wchar_t* str1;
	wchar_t* str2;
	NODE* Next;
};

class CQueue
{
private:
	NODE* First, * Last, * Pointer;
	int Count;

public:
	CQueue();
	~CQueue();

	int GetCount();
	bool IsEmpty();
	void Add(wchar_t* str1, wchar_t* str2);
	void Remove(wchar_t** str1, wchar_t** str2);

	void Clear();

};
