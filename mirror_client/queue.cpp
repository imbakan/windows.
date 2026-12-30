
#include "framework.h"
#include "queue.h"

CQueue::CQueue()
{
	First = Last = NULL;
	Count = 0;
}

CQueue::~CQueue()
{
	Clear();
}

int CQueue::GetCount()
{
	return Count;
}

bool CQueue::IsEmpty()
{
	return (Count == 0);
}

//                                                                       add
//                                                               <---------------
//      First                                             Last                     Node
//     +----+    +----+    +----+    +----+    +----+    +----+                   +----+
//     |    |--->|    |--->|    |--->|    |--->|    |--->|    |---> NULL          |    |---> NULL
//     +----+    +----+    +----+    +----+    +----+    +----+                   +----+
//
void CQueue::Add(wchar_t* str1, wchar_t* str2)
{
	NODE* Node;
	size_t n1, n2;

	Node = new NODE;

	n1 = wcslen(str1) + 1;
	n2 = wcslen(str2) + 1;

	Node->str1 = new wchar_t[n1];
	Node->str2 = new wchar_t[n2];

	wcscpy_s(Node->str1, n1, str1);
	wcscpy_s(Node->str2, n2, str2);

	Node->Next = NULL;

	if (IsEmpty())
	{
		First = Last = Node;
	}
	else
	{
		Last->Next = Node;
		Last = Node;
	}

	Count++;
}

//               remove
//         <-----------------
//      First                                                                 Last
//     +----+              +----+    +----+    +----+    +----+    +----+    +----+
//     |    |--->          |    |--->|    |--->|    |--->|    |--->|    |--->|    |---> NULL
//     +----+              +----+    +----+    +----+    +----+    +----+    +----+
//
void CQueue::Remove(wchar_t** str1, wchar_t** str2)
{
	NODE* Node;
	size_t n1, n2;

	Node = First;

	n1 = wcslen(Node->str1) + 1;
	n2 = wcslen(Node->str2) + 1;

	*str1 = new wchar_t[n1];
	*str2 = new wchar_t[n2];

	wcscpy_s(*str1, n1, Node->str1);
	wcscpy_s(*str2, n2, Node->str2);

	First = First->Next;
	Count--;

	if (IsEmpty())
		Last = First;

	delete[] Node->str1;
	delete[] Node->str2;
	delete Node;
}

void CQueue::Clear()
{
	wchar_t *str1, *str2;

	while (!IsEmpty()) {

		Remove(&str1, &str2);

		delete[] str1;
		delete[] str2;
	}
}
