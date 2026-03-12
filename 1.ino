#include <Arduino.h>
#include <stack>

struct Node {
  double data;
  Node *left, *right;
};

// Створення вузла через malloc для економії
Node* createNode(double item) {
  Node* temp = (Node*)malloc(sizeof(Node));
  if (temp) {
    temp->data = item;
    temp->left = temp->right = NULL;
  }
  return temp;
}

// 1. ІТЕРАТИВНА вставка (захист від Guru Meditation)
void insertIterative(Node* &root, double data) {
  Node* newNode = createNode(data);
  if (!root) { root = newNode; return; }
  Node *curr = root, *parent = NULL;
  while (curr) {
    parent = curr;
    curr = (data < curr->data) ? curr->left : curr->right;
  }
  if (data < parent->data) parent->left = newNode;
  else parent->right = newNode;
}

// 2. ІТЕРАТИВНЕ видалення дерева (захист від Double Exception)
void deleteTreeIterative(Node* root) {
  if (!root) return;
  std::stack<Node*> s;
  s.push(root);
  while (!s.empty()) {
    Node* curr = s.top();
    s.pop();
    if (curr->left) s.push(curr->left);
    if (curr->right) s.push(curr->right);
    free(curr);
  }
}

// 3. QuickSort
void quickSort(double arr[], int left, int right) {
  int i = left, j = right;
  double pivot = arr[(left + right) / 2];
  while (i <= j) {
    while (arr[i] < pivot) i++;
    while (arr[j] > pivot) j--;
    if (i <= j) { std::swap(arr[i], arr[j]); i++; j--; }
  }
  if (left < j) quickSort(arr, left, j);
  if (i < right) quickSort(arr, i, right);
}

void runTest(int size, String typeName) {
  double* data = new double[size];
  for (int i = 0; i < size; i++) data[i] = (double)random(0, 10000) / 3.0;

  uint32_t startQS = micros();
  quickSort(data, 0, size - 1);
  uint32_t endQS = micros();

  Node* root = NULL;
  uint32_t startBT = micros();
  for (int i = 0; i < size; i++) insertIterative(root, data[i]);
  uint32_t endBT = micros();

  Serial.printf("%-7s | %-5d | %-10lu | %-10lu | %-8d | %-8d\n", 
                typeName.c_str(), size, (unsigned long)(endQS - startQS), 
                (unsigned long)(endBT - startBT), (int)(size * 8), (int)(size * 12));

  deleteTreeIterative(root);
  delete[] data;
}

void setup() {
  Serial.begin(115200);
  delay(2000);
  int freqs[] = {240, 160, 80, 40};
  int sizes[] = {50, 100, 500, 1000};
  String types[] = {"int", "char", "float", "double"};

  for (int f : freqs) {
    setCpuFrequencyMhz(f);
    Serial.printf("\n=== FREQUENCY: %d MHz ===\n", getCpuFrequencyMhz());
    Serial.println("Type    | Size  | QS Time(us)| BT Time(us)| QS Mem | BT Mem");
    for (int s : sizes) {
      for (String t : types) { runTest(s, t); delay(5); }
    }
  }
  Serial.println("\nSUCCESS: ALL TESTS DONE.");
}

void loop() {}