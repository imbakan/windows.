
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

	//            First                                                              Last
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//           |     |--->|    |--->        |    |--->        |    |--->|    |--->|    |---> NULL
	//  NULL <---|     |<---|    |        <---|    |        <---|    |<---|    |<---|    |
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//                       Node1            Node               Node2
	//
	void Add1(NODE<T>* Node1, T value)
	{
		NODE<T>* Node;
		NODE<T>* Node2;

		Node = new NODE<T>;
		Node->value = value;
		Node->Prev = Node->Next = NULL;

		if (IsEmpty()) {
			First = Last = Node;
			Count++;
			return;
		}

		Node2 = Node1->Next;

		Node1->Next = Node;
		Node->Prev = Node1;

		if (Node2 != NULL) {
			Node2->Prev = Node;
			Node->Next = Node2;
		}

		if (Node->Next == NULL) Last = Node;
		if (Node->Prev == NULL) First = Node;

		Count++;
	}

	//            First                                                              Last
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//           |     |--->|    |--->        |    |--->        |    |--->|    |--->|    |---> NULL
	//  NULL <---|     |<---|    |        <---|    |        <---|    |<---|    |<---|    |
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//                       Node1            Node               Node2
	//
	void Add2(NODE<T>* Node2, T value)
	{
		NODE<T>* Node;
		NODE<T>* Node1;

		Node = new NODE<T>;
		Node->value = value;
		Node->Prev = Node->Next = NULL;

		if (IsEmpty()) {
			First = Last = Node;
			Count++;
			return;
		}

		Node1 = Node2->Prev;

		Node2->Prev = Node;
		Node->Next = Node2;

		if (Node1 != NULL) {
			Node1->Next = Node;
			Node->Prev = Node1;
		}

		if (Node->Next == NULL) Last = Node;
		if (Node->Prev == NULL) First = Node;

		Count++;
	}

	//                                                                               add
	//                                                                         <---------------
	//            First                                              Last
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+
	//           |     |--->|    |--->|    |--->|    |--->|    |--->|    |--->NULL       |    |--->
	//  NULL <---|     |<---|    |<---|    |<---|    |<---|    |<---|    |           <---|    |
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+
	//                                                               Node1    Node2       Node
	//

	void Add(T value)
	{
		Add1(Last, value);
	}

	//                       push
	//                -------------->
	//                               First                                   Last
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//           |     |--->        |    |--->|    |--->|    |--->|    |--->|    |---> NULL
	//  NULL <---|     |        <---|    |<---|    |<---|    |<---|    |<---|    |
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//  Node1     Node               Node2
	//
	void Push(T value)
	{
		Add2(First, value);
	}

	//            First                        Node                                  Last
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//           |     |--->|    |--->        |    |--->        |    |--->|    |--->|    |--->
	//  NULL <---|     |<---|    |        <---|    |        <---|    |<---|    |<---|    |
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//                       Node1                               Node2
	//
	void Remove(NODE<T>* Node)
	{
		NODE<T>* Node1;
		NODE<T>* Node2;

		Node1 = Node->Prev;
		Node2 = Node->Next;

		if (Node1 != NULL) Node1->Next = Node2;
		if (Node2 != NULL) Node2->Prev = Node1;

		if (Node == First) First = First->Next;
		if (Node == Last) Last = Last->Prev;

		Count--;

		delete Node;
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
	void Remove(T* value)
	{
		*value = First->value;
		Remove(First);
	}

	//                       pop
	//                <--------------
	//            First                                                      Last
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//           |     |--->        |    |--->|    |--->|    |--->|    |--->|    |---> NULL
	//  NULL <---|     |        <---|    |<---|    |<---|    |<---|    |<---|    |
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//  Node1     Node               Node2
	//
	void Pop(T value)
	{
		Remove(value);
	}

	void Clear()
	{
		while (!IsEmpty())
			Remove(First);
	}

	int GetCount()
	{
		return Count;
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

	//            First                                                              Last
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//           |     |--->|    |--->        |    |--->        |    |--->|    |--->|    |---> NULL
	//  NULL <---|     |<---|    |        <---|    |        <---|    |<---|    |<---|    |
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//                       Node1            Node               Node2
	//
	void Add1(NODE<wchar_t*>* Node1, wchar_t* str)
	{
		NODE<wchar_t*>* Node;
		NODE<wchar_t*>* Node2;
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

		Node2 = Node1->Next;

		Node1->Next = Node;
		Node->Prev = Node1;

		if (Node2 != NULL) {
			Node2->Prev = Node;
			Node->Next = Node2;
		}

		if (Node->Next == NULL) Last = Node;
		if (Node->Prev == NULL) First = Node;

		Count++;
	}

	//            First                                                              Last
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//           |     |--->|    |--->        |    |--->        |    |--->|    |--->|    |---> NULL
	//  NULL <---|     |<---|    |        <---|    |        <---|    |<---|    |<---|    |
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//                       Node1            Node               Node2
	//
	void Add2(NODE<wchar_t*>* Node2, wchar_t* str)
	{
		NODE<wchar_t*>* Node;
		NODE<wchar_t*>* Node1;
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

		Node1 = Node2->Prev;

		Node2->Prev = Node;
		Node->Next = Node2;

		if (Node1 != NULL) {
			Node1->Next = Node;
			Node->Prev = Node1;
		}

		if (Node->Next == NULL) Last = Node;
		if (Node->Prev == NULL) First = Node;

		Count++;
	}

	//                                                                               add
	//                                                                         <---------------
	//            First                                              Last
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+
	//           |     |--->|    |--->|    |--->|    |--->|    |--->|    |--->NULL       |    |--->
	//  NULL <---|     |<---|    |<---|    |<---|    |<---|    |<---|    |           <---|    |
	//           +-----+    +----+    +----+    +----+    +----+    +----+               +----+
	//                                                               Node1    Node2       Node
	//

	void Add(wchar_t* str)
	{
		Add1(Last, str);
	}

	//                       push
	//                -------------->
	//                               First                                   Last
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//           |     |--->        |    |--->|    |--->|    |--->|    |--->|    |---> NULL
	//  NULL <---|     |        <---|    |<---|    |<---|    |<---|    |<---|    |
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//  Node1     Node               Node2
	//
	void Push(wchar_t* str)
	{
		Add2(First, str);
	}

	//            First                        Node                                  Last
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//           |     |--->|    |--->        |    |--->        |    |--->|    |--->|    |--->
	//  NULL <---|     |<---|    |        <---|    |        <---|    |<---|    |<---|    |
	//           +-----+    +----+            +----+            +----+    +----+    +----+
	//                       Node1                               Node2
	//
	void Remove(NODE<wchar_t*>* Node)
	{
		NODE<wchar_t*>* Node1;
		NODE<wchar_t*>* Node2;

		Node1 = Node->Prev;
		Node2 = Node->Next;

		if (Node1 != NULL) Node1->Next = Node2;
		if (Node2 != NULL) Node2->Prev = Node1;

		if (Node == First) First = First->Next;
		if (Node == Last) Last = Last->Prev;

		Count--;

		delete[] Node->str;
		delete Node;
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
		size_t n;

		n = wcslen(First->str) + 1;
		*str = new wchar_t[n];
		wcscpy_s(*str, n, First->str);

		Remove(First);
	}

	//                       pop
	//                <--------------
	//            First                                                      Last
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//           |     |--->        |    |--->|    |--->|    |--->|    |--->|    |---> NULL
	//  NULL <---|     |        <---|    |<---|    |<---|    |<---|    |<---|    |
	//           +-----+            +----+    +----+    +----+    +----+    +----+
	//  Node1     Node               Node2
	//
	void Pop(wchar_t** str)
	{
		Remove(str);
	}

	void Clear()
	{
		while (!IsEmpty())
			Remove(First);
	}

	int GetCount()
	{
		return Count;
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
