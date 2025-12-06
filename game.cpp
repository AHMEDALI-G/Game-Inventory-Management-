#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Item {
    int id;
    string name;
    int quantity;
    Item* next;
    Item* prev;
};

struct StackNode {
    Item data;
    string action;
    StackNode* next;
};

struct QueueNode {
    Item data;
    QueueNode* next;
};

class InventoryManager {
private:
    Item* head;
    Item* tail;
    StackNode* undoStack;
    QueueNode* pendingQueueFront;
    QueueNode* pendingQueueRear;

public:
    InventoryManager() {
        head = tail = nullptr;
        undoStack = nullptr;
        pendingQueueFront = pendingQueueRear = nullptr;
    }

    void addItem(int id, string name, int quantity) {
        Item* newItem = new Item{id, name, quantity, nullptr, tail};
        if (head == nullptr) head = tail = newItem;
        else {
            tail->next = newItem;
            tail = newItem;
        }
        cout << "\n\titem added successfully!\n";
    }

    void removeItem(int id) {
        if (head == nullptr) {
            cout << "\n\tinventory is empty!\n";
            return;
        }

        Item* temp = head;
        while (temp != nullptr && temp->id != id) temp = temp->next;

        if (temp == nullptr) {
            cout << "\n\titem not found!\n";
            return;
        }

        int qtyRemove;
        cout << "\n\tcurrent quantity of " << temp->name << ": " << temp->quantity << endl;
        cout << "\tenter quantity to remove: ";
        cin >> qtyRemove;

        pushUndo(temp->id, temp->name, temp->quantity, "remove");

        if (qtyRemove >= temp->quantity) {
            if (temp->prev != nullptr) temp->prev->next = temp->next;
            else head = temp->next;
            if (temp->next != nullptr) temp->next->prev = temp->prev;
            else tail = temp->prev;
            delete temp;
            cout << "\n\titem completely removed from inventory.\n";
        } else {
            temp->quantity -= qtyRemove;
            cout << "\n\tquantity updated. remaining quantity: " << temp->quantity << endl;
        }
    }

    void updateItem(int id) {
        Item* temp = head;
        while (temp != nullptr) {
            if (temp->id == id) {
                pushUndo(temp->id, temp->name, temp->quantity, "update");

                cout << "\tenter new name: ";
                cin >> temp->name;
                cout << "\tenter new quantity: ";
                cin >> temp->quantity;

                cout << "\n\titem updated successfully!\n";
                return;
            }
            temp = temp->next;
        }
        cout << "\n\titem not found!\n";
    }

    void searchItem(int id) {
        Item* temp = head;
        while (temp != nullptr) {
            if (temp->id == id) {
                cout << "\n\titem found:\n";
                cout << "\tid: " << temp->id << "\n\tname: " << temp->name
                     << "\n\tquantity: " << temp->quantity << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "\n\titem not found!\n";
    }

    void displayInventory() {
        if (head == nullptr) {
            cout << "\n\tinventory is empty!\n";
            return;
        }

        cout << "\n\t=====================================\n";
        cout << "\t           game inventory            \n";
        cout << "\t=====================================\n";
        cout << "\t" << left << setw(10) << "id" 
             << setw(20) << "name" 
             << setw(10) << "quantity" << endl;
        cout << "\t-------------------------------------\n";

        Item* temp = head;
        while (temp != nullptr) {
            cout << "\t" << left << setw(10) << temp->id
                 << setw(20) << temp->name
                 << setw(10) << temp->quantity << endl;
            temp = temp->next;
        }
        cout << "\t=====================================\n";
    }

    void sortByQuantity() {
        if (head == nullptr || head->next == nullptr) {
            cout << "\n\tinventory too small to sort.\n";
            return;
        }

        bool swapped;
        do {
            swapped = false;
            Item* current = head;
            while (current->next != nullptr) {
                if (current->quantity < current->next->quantity) {
                    swap(current->id, current->next->id);
                    swap(current->name, current->next->name);
                    swap(current->quantity, current->next->quantity);
                    swapped = true;
                }
                current = current->next;
            }
        } while (swapped);

        cout << "\n\tinventory sorted by quantity (descending).\n";
    }

    void pushUndo(int id, string name, int quantity, string action) {
        StackNode* node = new StackNode{{id, name, quantity, nullptr, nullptr}, action, undoStack};
        undoStack = node;
    }

    void undoLastAction() {
        if (undoStack == nullptr) {
            cout << "\n\tnothing to undo.\n";
            return;
        }
        StackNode* node = undoStack;
        undoStack = undoStack->next;

        addItem(node->data.id, node->data.name, node->data.quantity);
        cout << "\n\tundo performed: " << node->action << " for item " << node->data.name << endl;
        delete node;
    }

    void enqueueItemForUse(int id) {
        Item* temp = head;
        while (temp != nullptr && temp->id != id) temp = temp->next;

        if (temp == nullptr) {
            cout << "\n\titem not found!\n";
            return;
        }

        QueueNode* node = new QueueNode{*temp, nullptr};
        if (pendingQueueRear == nullptr) {
            pendingQueueFront = pendingQueueRear = node;
        } else {
            pendingQueueRear->next = node;
            pendingQueueRear = node;
        }

        cout << "\n\titem " << temp->name << " added to pending usage queue.\n";
    }

    void dequeueItemForUse() {
        if (pendingQueueFront == nullptr) {
            cout << "\n\tpending queue is empty.\n";
            return;
        }

        QueueNode* temp = pendingQueueFront;
        pendingQueueFront = pendingQueueFront->next;
        if (pendingQueueFront == nullptr) pendingQueueRear = nullptr;

        cout << "\n\titem used: " << temp->data.name 
             << " (quantity: " << temp->data.quantity << ")\n";
        delete temp;
    }

    void displayPendingQueue() {
        if (pendingQueueFront == nullptr) {
            cout << "\n\tpending queue is empty.\n";
            return;
        }

        cout << "\n\t--- pending items queue ---\n";
        cout << "\t" << left << setw(10) << "id" 
             << setw(20) << "name" 
             << setw(10) << "quantity" << endl;
        cout << "\t---------------------------\n";

        QueueNode* temp = pendingQueueFront;
        while (temp != nullptr) {
            cout << "\t" << left << setw(10) << temp->data.id
                 << setw(20) << temp->data.name
                 << setw(10) << temp->data.quantity << endl;
            temp = temp->next;
        }
        cout << "\t---------------------------\n";
    }
};

void displayMenu() {
    cout << "\n\t========================================\n";
    cout << "\t        game inventory manager          \n";
    cout << "\t========================================\n";
    cout << "\t1. add item\n";
    cout << "\t2. remove item\n";
    cout << "\t3. update item\n";
    cout << "\t4. search item\n";
    cout << "\t5. display inventory\n";
    cout << "\t6. sort inventory by quantity (descending)\n";
    cout << "\t7. undo last removal/update (stack)\n";
    cout << "\t8. enqueue item for use (queue)\n";
    cout << "\t9. dequeue item for use (queue)\n";
    cout << "\t10. display pending use queue\n";
    cout << "\t11. exit\n";
    cout << "\t========================================\n";
    cout << "\tenter your choice: ";
}

int main() {
    InventoryManager manager;
    int choice, id, quantity;
    string name;

    while (true) {
        displayMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "\tenter item id: "; cin >> id;
                cout << "\tenter item name: "; cin >> name;
                cout << "\tenter quantity: "; cin >> quantity;
                manager.addItem(id, name, quantity);
                break;
            case 2:
                cout << "\tenter item id to remove: "; cin >> id;
                manager.removeItem(id);
                break;
            case 3:
                cout << "\tenter item id to update: "; cin >> id;
                manager.updateItem(id);
                break;
            case 4:
                cout << "\tenter item id to search: "; cin >> id;
                manager.searchItem(id);
                break;
            case 5:
                manager.displayInventory();
                break;
            case 6:
                manager.sortByQuantity();
                break;
            case 7:
                manager.undoLastAction();
                break;
            case 8:
                cout << "\tenter item id to enqueue for use: "; cin >> id;
                manager.enqueueItemForUse(id);
                break;
            case 9:
                manager.dequeueItemForUse();
                break;
            case 10:
                manager.displayPendingQueue();
                break;
            case 11:
                cout << "\n\texiting program...\n";
                return 0;
            default:
                cout << "\tinvalid choice! try again.\n";
        }
    }
}
