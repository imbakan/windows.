
#include "framework.h"

#pragma once

template <typename T>

struct NODE
{
	T value;
	NODE* Prev;
	NODE* Next;
};

template <typename T>

class CLinkedList
{
private:
	NODE<T>* First;
	NODE<T>* Last;
	NODE<T>* Pointer;
	int Count;

public:

	CLinkedList()
	{
		First = Last = NULL;
		Count = 0;
	}

	~CLinkedList()
	{
		Clear();
	}

	//                                                                               add
	//                                                                         <---------------
	//            First                                              Last                 Node
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+
	//           |     |--->|    |--->|    |--->|    |--->|    |--->|    |--->NULL       |    |--->
	//  NULL <---|     |<---|    |<---|    |<---|    |<---|    |<---|    |           <---|    |
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+

	void Add(T value)
	{
		NODE<T>* Node;

		Node = new NODE<T>;
		Node->value = value;
		Node->Prev = Node->Next = NULL;

		if (IsEmpty()) {
			First = Last = Node;
			Count++;
			return;
		}

		Last->Next = Node;
		Node->Prev = Last;
		Last = Node;

		Count++;
	}

	//                           remove
	//                     <---------------
	//                First                                                                       Last
	//               +-----+                   +----+    +----+    +----+    +----+    +----+    +----+
	//               |     |--->               |    |--->|    |--->|    |--->|    |--->|    |--->|    |---> NULL
	//      NULL <---|     |               <---|    |<---|    |<---|    |<---|    |<---|    |<---|    |
	//               +-----+                   +----+    +----+    +----+    +----+    +----+    +----+

	void Remove(T* value)
	{
		NODE<T>* Node;

		Node = First;

		*value = Node->value;

		First = First->Next;
		--Count;

		if (IsEmpty())
			Last = First;
		else
			First->Prev = NULL;

		delete Node;
	}

	//                           push
	//                      --------------->
	//                 Node                     First                                             Last
	//               +-----+                   +----+    +----+    +----+    +----+    +----+    +----+
	//               |     |--->               |    |--->|    |--->|    |--->|    |--->|    |--->|    |---> NULL
	//      NULL <---|     |               <---|    |<---|    |<---|    |<---|    |<---|    |<---|    |
	//               +-----+                   +----+    +----+    +----+    +----+    +----+    +----+

	void Push(T value)
	{
		NODE<T>* Node;

		Node = new NODE<T>;
		Node->value = value;
		Node->Prev = Node->Next = NULL;

		if (IsEmpty()) {
			First = Last = Node;
			Count++;
			return;
		}

		First->Prev = Node;
		Node->Next = First;
		First = Node;

		Count++;
	}

	//                       pop
	//                <--------------
	//            First                                                      Last
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//           |     |--->        |    |--->|    |--->|    |--->|    |--->|    |---> NULL
	//  NULL <---|     |        <---|    |<---|    |<---|    |<---|    |<---|    |
	//           +-----+            +----+    +----+    +----+    +----+    +----+

	void Pop(T value)
	{
	
	}

	void Clear()
	{
		T value;

		while (!IsEmpty())
			Remove(&value);
	}

	int GetCount()
	{
		return Count;
	}

	int GetSize()
	{
		return 0;
	}

	bool IsEmpty()
	{
		return (Count == 0);
	}

};

/****************************************************************/
/*                    TEMPLATE SPECIALIZATION                   */
/****************************************************************/

template <>

struct NODE<wchar_t*>
{
	wchar_t* str;
	NODE* Prev;
	NODE* Next;
};

template <>

class CLinkedList<wchar_t*>
{
private:
	NODE<wchar_t*>* First;
	NODE<wchar_t*>* Last;
	NODE<wchar_t*>* Pointer;
	int Count;

public:

	CLinkedList()
	{
		First = Last = NULL;
		Count = 0;
	}

	~CLinkedList()
	{
		Clear();
	}

	//                                                                               add
	//                                                                         <---------------
	//            First                                              Last                 Node
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+
	//           |     |--->|    |--->|    |--->|    |--->|    |--->|    |--->NULL       |    |--->
	//  NULL <---|     |<---|    |<---|    |<---|    |<---|    |<---|    |           <---|    |
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+

	void Add(wchar_t* str)
	{
		NODE<wchar_t*>* Node;
		size_t n;

		Node = new NODE<wchar_t*>;

		n = wcslen(str) + 1;
		Node->str = new wchar_t[n];
		wcscpy_s(Node->str, n, str);

		Node->Prev = Node->Next = NULL;

		if (IsEmpty()) {
			First = Last = Node;
			Count++;
			return;
		}

		Last->Next = Node;
		Node->Prev = Last;
		Last = Node;

		Count++;
	}

	//                           remove
	//                     <---------------
	//                First                                                                       Last
	//               +-----+                   +----+    +----+    +----+    +----+    +----+    +----+
	//               |     |--->               |    |--->|    |--->|    |--->|    |--->|    |--->|    |---> NILL
	//      NULL <---|     |               <---|    |<---|    |<---|    |<---|    |<---|    |<---|    |
	//               +-----+                   +----+    +----+    +----+    +----+    +----+    +----+
	//      Node1     Node                      Node2
	//
	void Remove(wchar_t** str)
	{
		NODE<wchar_t*>* Node;
		size_t n;

		Node = First;

		n = wcslen(First->str) + 1;
		*str = new wchar_t[n];
		wcscpy_s(*str, n, First->str);

		First = First->Next;
		--Count;

		if (IsEmpty())
			Last = First;
		else
			First->Prev = NULL;

		delete[] Node->str;
		delete Node;
	}

	//                                                                               push
	//                                                                         <---------------
	//            First                                              Last                 Node
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+
	//           |     |--->|    |--->|    |--->|    |--->|    |--->|    |--->NULL       |    |--->
	//  NULL <---|     |<---|    |<---|    |<---|    |<---|    |<---|    |           <---|    |
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+


	void Push(wchar_t* str)
	{
		NODE<wchar_t*>* Node;
		size_t n;

		Node = new NODE<wchar_t*>;

		n = wcslen(str) + 1;
		Node->str = new wchar_t[n];
		wcscpy_s(Node->str, n, str);

		Node->Prev = Node->Next = NULL;

		if (IsEmpty()) {
			First = Last = Node;
			Count++;
			return;
		}

		Last->Next = Node;
		Node->Prev = Last;
		Last = Node;

		Count++;
	}

	//                                                                                 pop
	//                                                                           --------------->
	//                First                                                                Last
	//               +-----+    +----+    +----+    +----+    +----+    +----+            +----+
	//               |     |--->|    |--->|    |--->|    |--->|    |--->|    |--->        |    |---> NULL
	//      NULL <---|     |<---|    |<---|    |<---|    |<---|    |<---|    |        <---|    |
	//               +-----+    +----+    +----+    +----+    +----+    +----+            +----+

	void Pop(wchar_t** str)
	{
		NODE<wchar_t*>* Node;
		size_t n;

		Node = Last;

		n = wcslen(Node->str) + 1;
		*str = new wchar_t[n];
		wcscpy_s(*str, n, Node->str);

		Last = Last->Prev;
		Count--;

		if (IsEmpty())
			First = Last;
		else
			Last->Next = NULL;

		delete[] Node->str;
		delete Node;
	}

	void Clear()
	{
		wchar_t* str;

		while (!IsEmpty()) {
			Remove(&str);
			delete[] str;
		}
	}

	int GetCount()
	{
		return Count;
	}

	int GetSize()
	{
		NODE<wchar_t*>* Node;
		size_t len, total;
		int size;

		total = 0;

		Node = First;

		while (Node != NULL) {

			len = wcslen(Node->str) + 1;
			total += len;

			Node = Node->Next;
		}

		size = (int)(total * sizeof(wchar_t));

		return size;
	}

	bool IsEmpty()
	{
		return (Count == 0);
	}

	void Reset()
	{
		Pointer = First;
	}

	bool Read(wchar_t** str)
	{
		if (Pointer == NULL) return false;

		*str = Pointer->str;

		Pointer = Pointer->Next;

		return true;
	}
};
