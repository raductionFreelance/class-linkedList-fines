#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Val{
    int sum;
    string type;
    
    Val() : sum(0), type(" "){};
    Val(int s, string t) : sum(s), type(t){};
};

struct Node{
    int carNumber;
    vector<Val> value;
    Node* next;
    Node* prev;
    
    Node(int n) : carNumber(n), next(nullptr), prev(nullptr) {};
    Node(int n, vector<Val> v) : carNumber(n), value(v), next(nullptr), prev(nullptr){};
};

class Tree{
private:
    Node* root;
    Node* tail;
public:
    Tree() : root(nullptr), tail(nullptr){};
    
    void addFine(int num, int s, string type){
            Node* current = root;
            while(current){
                if (num == current->carNumber){
                    current->value.push_back(Val(s, type));
                    return;
                }
                current = current->next;
            }
            cout << "Car " << num << " not found!\n";
        }
    
    void addCar(int num) {
            Node* tmp = new Node(num);

            if (!root) {
                root = tail = tmp;
            } else {
                tail->next = tmp;
                tmp->prev = tail;
                tail = tmp;
            }
        }
    
    void print(){
        Node* current = root;
        while(current){
            cout << "Car number:" << current->carNumber << endl;
            for (int i=0; i<current->value.size(); i++){
                cout << "Reason for fine: " << current->value[i].type << ", fine's sum for paying: " << current->value[i].sum << endl;
            }
            current = current->next;
        }
    }
    void printCar(int num){
        Node* current = root;
        while(current){
            if (num == current->carNumber){
                for (int i=0; i<current->value.size(); i++){
                    cout << "Reason for fine: " << current->value[i].type << ", fine's sum for paying: " << current->value[i].sum << endl;
                }
                return;
            }
            current = current->next;
        }
        cout << "Car " << num << " not found!\n";
    }
    
    
};

int main() {
    Tree fines;

    fines.addCar(101);
    fines.addCar(202);

    fines.addFine(101, 500, "Speeding");
    fines.addFine(101, 300, "Parking");
    fines.addFine(202, 1000, "Red light");

    cout << "=== All cars ===\n";
    fines.print();

    cout << "\n=== Car 101 ===\n";
    fines.printCar(101);

    cout << "\n=== Car 999 (not found) ===\n";
    fines.printCar(999);

    return 0;
}

