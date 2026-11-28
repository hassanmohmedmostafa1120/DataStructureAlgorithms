#include <iostream>
using namespace std;

struct Node {
    int Data;
    Node* next;
};

void mySwap(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

// ---------- Array algorithms ----------

void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < size; j++) {
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        if (minIndex != i)
            mySwap(arr[i], arr[minIndex]);
    }
}

void bubbleSort(int arr[], int size) {
    bool swapped = true;
    for (int i = 0; i < size - 1 && swapped; i++) {
        swapped = false;
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                mySwap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
    }
}

void mergeSort(int arr[], int low, int high) {
    if (low >= high)
        return;

    int mid = low + (high - low) / 2;
    mergeSort(arr, low, mid);
    mergeSort(arr, mid + 1, high);

    int* temp = new int[high - low + 1];
    int i = low, j = mid + 1, k = 0;

    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }
    while (i <= mid)
        temp[k++] = arr[i++];
    while (j <= high)
        temp[k++] = arr[j++];

    for (int x = 0; x < k; x++)
        arr[low + x] = temp[x];

    delete[] temp;
}

void quickSort(int arr[], int low, int high) {
    if (low >= high)
        return;

    int pivot = arr[high];
    int i = low;
    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            mySwap(arr[i], arr[j]);
            i++;
        }
    }
    mySwap(arr[i], arr[high]);

    quickSort(arr, low, i - 1);
    quickSort(arr, i + 1, high);
}

int binarySearch(int arr[], int size, int target) {
    int low = 0, high = size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == target)
            return mid;
        else if (arr[mid] < target)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// ---------- Linked list algorithms ----------

void selectionSort(Node* head) {
    for (Node* i = head; i != NULL; i = i->next) {
        Node* minNode = i;
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (j->Data < minNode->Data)
                minNode = j;
        }
        mySwap(i->Data, minNode->Data);
    }
}

void bubbleSort(Node* head) {
    bool swapped = true;
    Node* end = NULL;

    while (swapped) {
        swapped = false;
        for (Node* cur = head; cur != NULL && cur->next != end; cur = cur->next) {
            if (cur->Data > cur->next->Data) {
                mySwap(cur->Data, cur->next->Data);
                swapped = true;
            }
        }
        // the largest value is now in place, so shrink the range
        Node* cur = head;
        while (cur != NULL && cur->next != end)
            cur = cur->next;
        end = cur;
    }
}

// finds the middle node between start and end (end is not included)
Node* getMiddle(Node* start, Node* end) {
    Node* slow = start;
    Node* fast = start;
    while (fast != end && fast->next != end) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

Node* binarySearch(Node* head, int target) {
    Node* start = head;
    Node* end = NULL;

    while (start != end) {
        Node* mid = getMiddle(start, end);
        if (mid->Data == target)
            return mid;
        else if (mid->Data < target)
            start = mid->next;
        else
            end = mid;
    }
    return NULL;
}


Node* makeList(int arr[], int size) {
    Node* head = NULL;
    for (int i = size - 1; i >= 0; i--) {
        Node* newNode = new Node;
        newNode->Data = arr[i];
        newNode->next = head;
        head = newNode;
    }
    return head;
}

void printList(Node* head) {
    for (Node* cur = head; cur != NULL; cur = cur->next)
        cout << cur->Data << " ";
    cout << endl;
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void deleteList(Node* &head) {
    while (head != NULL) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}


int main() {
    int arr[8] = {64, 25, 12, 22, 11, 90, 5, 25};
    int size = 8;

    Node* list = makeList(arr, size);
    selectionSort(list);
    cout << "List selection sort: ";
    printList(list);
    deleteList(list);

    list = makeList(arr, size);
    bubbleSort(list);
    cout << "List bubble sort: ";
    printList(list);

    if (binarySearch(list, 22) != NULL)
        cout << "List binary search 22: found" << endl;
    else
        cout << "List binary search 22: not found" << endl;

    if (binarySearch(list, 100) != NULL)
        cout << "List binary search 100: found" << endl;
    else
        cout << "List binary search 100: not found" << endl;

    deleteList(list);

    cout << endl;

    int a1[8] = {64, 25, 12, 22, 11, 90, 5, 25};
    selectionSort(a1, size);
    cout << "Array selection sort: ";
    printArray(a1, size);

    int a2[8] = {64, 25, 12, 22, 11, 90, 5, 25};
    bubbleSort(a2, size);
    cout << "Array bubble sort: ";
    printArray(a2, size);

    int a3[8] = {64, 25, 12, 22, 11, 90, 5, 25};
    mergeSort(a3, 0, size - 1);
    cout << "Array merge sort: ";
    printArray(a3, size);

    int a4[8] = {64, 25, 12, 22, 11, 90, 5, 25};
    quickSort(a4, 0, size - 1);
    cout << "Array quick sort: ";
    printArray(a4, size);

    int index = binarySearch(a1, size, 22);
    if (index != -1)
        cout << "Array binary search 22: found at index " << index << endl;
    else
        cout << "Array binary search 22: not found" << endl;

    index = binarySearch(a1, size, 100);
    if (index != -1)
        cout << "Array binary search 100: found at index " << index << endl;
    else
        cout << "Array binary search 100: not found" << endl;

    return 0;
}
