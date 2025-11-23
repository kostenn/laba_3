#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <fstream>

using namespace std;

string read_from_file(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Ошибка: не удалось открыть файл " + filename);
    }

    string expression;
    getline(file, expression);
    file.close();

    if (expression.empty()) {
        throw runtime_error("Ошибка: файл пустой");
    }

    return expression;
}

struct Node {
    int value;
    Node* left;
    Node* right;

    Node(int val) : value(val), left(nullptr), right(nullptr) {}
};

class binary_tree {
private:
    Node* root;

    void clear(Node* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

    void dfs(Node* node, vector<int>& result) {
        if (node) {
            result.push_back(node->value);
            dfs(node->left, result);
            dfs(node->right, result);
        }
    }

    Node* parse_expression(const string& expr, int& index, bool& error) {
        while (index < expr.length() && isspace(expr[index])) {
            index++;
        }

        if (index >= expr.length() || expr[index] != '(') {
            error = true;
            return nullptr;
        }
        index++;

        while (index < expr.length() && isspace(expr[index])) {
            index++;
        }

        int value = 0;
        bool has_number = false;
        while (index < expr.length() && isdigit(expr[index])) {
            value = value * 10 + (expr[index] - '0');
            has_number = true;
            index++;
        }

        if (!has_number) {
            error = true;
            return nullptr;
        }

        Node* node = new Node(value);
        int child_count = 0;

        while (index < expr.length() && expr[index] != ')') {
            if (expr[index] == '(') {
                if (child_count >= 2) {
                    error = true;
                    delete node;
                    return nullptr;
                }

                Node* child = parse_expression(expr, index, error);
                if (error) {
                    delete node;
                    return nullptr;
                }

                if (child_count == 0) {
                    node->left = child;
                }
                else {
                    node->right = child;
                }
                child_count++;
            }
            else {
                index++;
            }
        }

        if (index >= expr.length() || expr[index] != ')') {
            error = true;
            delete node;
            return nullptr;
        }
        index++;

        return node;
    }

public:
    binary_tree() : root(nullptr) {}

    ~binary_tree() {
        clear(root);
    }

    bool parse(const string& expression) {
        cout << "Парсим выражение: " << expression << endl;

        if (expression.empty()) {
            cout << "Ошибка: пустая строка!" << endl;
            return false;
        }

        int bracket_count = 0;
        for (char c : expression) {
            if (c == '(') bracket_count++;
            else if (c == ')') bracket_count--;
        }
        if (bracket_count != 0) {
            cout << "Ошибка: неправильные скобки!" << endl;
            return false;
        }

        int index = 0;
        bool error = false;
        root = parse_expression(expression, index, error);

        if (error || index != expression.length()) {
            cout << "Ошибка парсинга!" << endl;
            clear(root);
            root = nullptr;
            return false;
        }

        cout << "Дерево успешно построено!" << endl;
        return true;
    }

    vector<int> depth_first_traversal() {
        vector<int> result;
        dfs(root, result);
        return result;
    }

    void print() {
        cout << "Обход в глубину: ";
        auto values = depth_first_traversal();
        for (int val : values) {
            cout << val << " ";
        }
        cout << endl;
    }

    Node* getRoot() const { return root; }
};

struct AVLNode {
    int value;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(int val) : value(val), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    int get_height(AVLNode* node) {
        return node ? node->height : 0;
    }

  
    int get_balance(AVLNode* node) {
        return node ? get_height(node->left) - get_height(node->right) : 0;
    }

    void update_height(AVLNode* node) {
        if (node) {
            node->height = 1 + max(get_height(node->left), get_height(node->right));
        }
    }

    AVLNode* right_rotate(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        update_height(y);
        update_height(x);

        return x;
    }

    AVLNode* left_rotate(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        update_height(x);
        update_height(y);

        return y;
    }

    AVLNode* balance_node(AVLNode* node) {
        if (!node) return nullptr;

        update_height(node);
        int balance = get_balance(node);

        if (balance > 1 && get_balance(node->left) >= 0) {
            return right_rotate(node);
        }

        if (balance > 1 && get_balance(node->left) < 0) {
            node->left = left_rotate(node->left);
            return right_rotate(node);
        }

        if (balance < -1 && get_balance(node->right) <= 0) {
            return left_rotate(node);
        }

        if (balance < -1 && get_balance(node->right) > 0) {
            node->right = right_rotate(node->right);
            return left_rotate(node);
        }

        return node;
    }

    AVLNode* insert(AVLNode* node, int value) {
        if (!node) return new AVLNode(value);

        if (value < node->value) {
            node->left = insert(node->left, value);
        }
        else if (value > node->value) {
            node->right = insert(node->right, value);
        }
        else {
            return node; 
        }

        return balance_node(node);
    }

    AVLNode* find_min(AVLNode* node) {
        while (node && node->left) {
            node = node->left;
        }
        return node;
    }

    AVLNode* remove(AVLNode* node, int value) {
        if (!node) return nullptr;

        if (value < node->value) {
            node->left = remove(node->left, value);
        }
        else if (value > node->value) {
            node->right = remove(node->right, value);
        }
        else {
            if (!node->left || !node->right) {
                AVLNode* temp = node->left ? node->left : node->right;
                if (!temp) {
                    temp = node;
                    node = nullptr;
                }
                else {
                    *node = *temp;
                }
                delete temp;
            }
            else {
                AVLNode* temp = find_min(node->right);
                node->value = temp->value;
                node->right = remove(node->right, temp->value);
            }
        }

        if (!node) return nullptr;

        return balance_node(node);
    }

    bool search(AVLNode* node, int value) {
        if (!node) return false;

        if (value == node->value) return true;
        else if (value < node->value) return search(node->left, value);
        else return search(node->right, value);
    }

    void clear(AVLNode* node) {
        if (node) {
            clear(node->left);
            clear(node->right);
            delete node;
        }
    }

    void copy_from_binary_tree(Node* binaryNode) {
        if (binaryNode) {
            insert(binaryNode->value);
            copy_from_binary_tree(binaryNode->left);
            copy_from_binary_tree(binaryNode->right);
        }
    }

public:
    AVLTree() : root(nullptr) {}

    ~AVLTree() {
        clear(root);
    }

    void insert(int value) {
        root = insert(root, value);
    }

    void remove(int value) {
        root = remove(root, value);
    }

    bool search(int value) {
        return search(root, value);
    }

    void buildFromBinaryTree(Node* binaryRoot) {
        clear(root);
        root = nullptr;
        copy_from_binary_tree(binaryRoot);
    }

    vector<int> breadth_first_traversal() {
        vector<int> result;
        if (!root) return result;

        queue<AVLNode*> q;
        q.push(root);

        while (!q.empty()) {
            AVLNode* current = q.front();
            q.pop();

            result.push_back(current->value);

            if (current->left) {
                q.push(current->left);
            }
            if (current->right) {
                q.push(current->right);
            }
        }

        return result;
    }

    vector<int> depth_first_pre_order() {
        vector<int> result;
        if (!root) return result;

        stack<AVLNode*> s;
        s.push(root);

        while (!s.empty()) {
            AVLNode* current = s.top();
            s.pop();

            result.push_back(current->value);

            if (current->right) {
                s.push(current->right);
            }
            if (current->left) {
                s.push(current->left);
            }
        }

        return result;
    }

    vector<int> depth_first_in_order() {
        vector<int> result;
        stack<AVLNode*> s;
        AVLNode* current = root;

        while (current || !s.empty()) {
            while (current) {
                s.push(current);
                current = current->left;
            }

            current = s.top();
            s.pop();
            result.push_back(current->value);

            current = current->right;
        }

        return result;
    }

    vector<int> depth_first_post_order() {
        vector<int> result;
        if (!root) return result;

        stack<AVLNode*> s1, s2;
        s1.push(root);

        while (!s1.empty()) {
            AVLNode* current = s1.top();
            s1.pop();
            s2.push(current);

            if (current->left) {
                s1.push(current->left);
            }
            if (current->right) {
                s1.push(current->right);
            }
        }

        while (!s2.empty()) {
            result.push_back(s2.top()->value);
            s2.pop();
        }

        return result;
    }

    int get_tree_height() {
        return get_height(root);
    }
};

int main() {
    setlocale(0, "");
    cout << "Лабораторная работа: Деревья " << endl;

    try {
        string expression = read_from_file("test_data.txt");
        cout << "Исходное выражение: " << expression << endl;

        cout << "\nШаг 1: Обычное бинарное дерево" << endl;
        binary_tree binaryTree;
        if (binaryTree.parse(expression)) {
            binaryTree.print();
        }
        else {
            cout << "Ошибка построения обычного дерева!" << endl;
            return 1;
        }

        cout << "\nШаг 2: АВЛ дерево" << endl;
        AVLTree avlTree;
        avlTree.buildFromBinaryTree(binaryTree.getRoot());
        cout << "АВЛ дерево построено! Высота: " << avlTree.get_tree_height() << endl;

        cout << "\nШаг 3: Обходы АВЛ дерева" << endl;

        cout << "1. В ширину: ";
        auto bfs = avlTree.breadth_first_traversal();
        for (int val : bfs) cout << val << " ";
        cout << endl;

        cout << "2. В глубину Pre-order: ";
        auto pre = avlTree.depth_first_pre_order();
        for (int val : pre) cout << val << " ";
        cout << endl;

        cout << "3. В глубину In-order: ";
        auto in = avlTree.depth_first_in_order();
        for (int val : in) cout << val << " ";
        cout << endl;

        cout << "4. В глубину Post-order: ";
        auto post = avlTree.depth_first_post_order();
        for (int val : post) cout << val << " ";
        cout << endl;

        cout << "\nШаг 4: Операции АВЛ дерева " << endl;

        int searchValue = 5;
        cout << "Поиск " << searchValue << ": "
            << (avlTree.search(searchValue) ? "найдено" : "не найдено") << endl;

        int insertValue = 12;
        cout << "Вставка " << insertValue << endl;
        avlTree.insert(insertValue);

        cout << "Поиск " << insertValue << " после вставки: "
            << (avlTree.search(insertValue) ? "найдено" : "не найдено") << endl;

        cout << "Обход In-order после вставки: ";
        auto inAfter = avlTree.depth_first_in_order();
        for (int val : inAfter) cout << val << " ";
        cout << endl;

        cout << "Удаление " << insertValue << endl;
        avlTree.remove(insertValue);

        cout << "Поиск " << insertValue << " после удаления: "
            << (avlTree.search(insertValue) ? "найдено" : "не найдено") << endl;

    }
    catch (const exception& e) {
        cout << e.what() << endl;
        return 1;
    }

    cout << "\nПрограмма завершена успешно" << endl;
    return 0;
}