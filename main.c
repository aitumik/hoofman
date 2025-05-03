#include <stdio.h>
#include <stdlib.h>

#define MAX_TREE_HT 50

struct Node {
	char item;
	int freq;
	struct Node *left,*right;
};

struct MinHeap {
	unsigned size;
	unsigned capacity;
	struct Node **arr;
};

void printArray(int arr[],int n);

struct Node *newNode(char item,int freq) {
	struct Node *temp = (struct Node *)malloc(sizeof(struct Node));

	temp->left = temp->right = NULL;
	temp->item = item;
	temp->freq = freq;

	return temp;
}

struct MinHeap *createMinHeap(int capacity) {
	struct MinHeap *minHeap = (struct MinHeap *)malloc(sizeof(struct MinHeap));

	minHeap->size = 0;
	minHeap->capacity = capacity;

	minHeap->arr = (struct Node **)malloc(minHeap->capacity * sizeof(struct Node *));
	return minHeap;
}

// todo : later check why its a double pointer, I honestly do not understand 
// what is going on below here
void swapNodes(struct Node **a,struct Node **b) {
	struct Node *t = *a;
	*a = *b;
	*b = t;
}

void minHeapify(struct MinHeap *heap,int idx) {
	int smallest = idx;
	int left = 2 * idx + 1;
	int right = 2 * idx + 2;

	if(left < heap->size && heap->arr[left]->freq < heap->arr[smallest]->freq) {
		smallest = left;
	}
	if(right < heap->size && heap->arr[right]->freq < heap->arr[smallest]->freq) {
		smallest = right;
	}
	if(smallest != idx) {
		swapNodes(&heap->arr[smallest],&heap->arr[idx]);
		minHeapify(heap,smallest);
	}
}

int checkSizeOne(struct MinHeap *heap) {
	return (heap->size == 1);
}

struct Node *extractMin(struct MinHeap *heap) {
	struct Node *temp = heap->arr[0];
	heap->arr[0] = heap->arr[heap->size - 1];

	--heap->size;
	minHeapify(heap,0);

	return temp;
}

void insertMinHeapNode(struct MinHeap *heap,struct Node *node) {
	++heap->size;
	int i = heap->size - 1;

	while(i && node->freq < heap->arr[(i - 1) / 2]->freq) {
		heap->arr[i] = heap->arr[(i - 1) / 2];
		i = (i - 1) / 2;
	}
	heap->arr[i] = node;
}

void buildMinHeap(struct MinHeap *heap) {
	int n = heap->size - 1;

	for(int i = (n - 1) / 2; i >= 0; --i) {
		minHeapify(heap,i);
	}
}

int isLeaf(struct Node *root) {
	return !(root->left) && !(root->right);
}

struct MinHeap *createAndBuildMinHeap(char items[],int freq[],int size) {
	struct MinHeap *heap = createMinHeap(size);

	for(int i = 0; i < size; i++) {
		heap->arr[i] = newNode(items[i],freq[i]);
	}
	heap->size = size;
	buildMinHeap(heap);

	return heap;
}

struct Node *buildHuffmanTree(char items[], int freq[],int size) {
	struct Node *left,*right,*top;
	struct MinHeap *heap = createAndBuildMinHeap(items,freq,size);

	while(!checkSizeOne(heap)) {
		left = extractMin(heap);
		right = extractMin(heap);

		top = newNode('z',left->freq + right->freq);
		top->left = left;
		top->right = right;

		insertMinHeapNode(heap,top);
	}

	return extractMin(heap);
}

void printHuffManCodes(struct Node *root,int arr[],int top) {
	if(root->left) {
		arr[top] = 0;
		printHuffManCodes(root->left,arr,top + 1);
	}
	if(root->right) {
		arr[top] = 1;
		printHuffManCodes(root->right,arr,top + 1);
	}
	if(isLeaf(root)) {
		printf(" %c  | ",root->item);
		printArray(arr,top);
	}
}

void HuffmanCodes(char items[],int freq[],int size) {
	struct Node *root = buildHuffmanTree(items,freq,size);

	int arr[MAX_TREE_HT],top = 0;
	printHuffManCodes(root,arr,top);
}

void printArray(int arr[],int size) {
	for(int i = 0; i < size; i++) {
		printf("%d",arr[i]);
	}
	printf("\n");
}

int main() {
	char arr[] = {'A','B','C','D'};
	int freq[] = {5,1,6,3};

	int size = sizeof(arr) / sizeof(arr[0]);

	printf("Char | Huffman Code ");
	printf("\n-------------------\n");

	HuffmanCodes(arr,freq,size);
}
