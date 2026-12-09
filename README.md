# 🎮 Game Inventory Management System

A console-based **game inventory manager** in **C++** that puts core data structures to work: a **linked list** for items, a **stack** for undo and a **queue** for pending item usage.

---

## ✨ Features

| Option | Action | Data structure |
|--------|--------|----------------|
| 1 | Add item | Linked list |
| 2 | Remove item (full or partial quantity) | Linked list |
| 3 | Update item name / quantity | Linked list |
| 4 | Search item by ID | Linked list |
| 5 | Display inventory | Linked list |
| 6 | Sort inventory by quantity (descending) | Sorting |
| 7 | Undo last removal / update | **Stack** |
| 8 | Add item to "pending use" queue | **Queue** |
| 9 | Use next item from the queue | **Queue** |
| 10 | Show pending use queue | **Queue** |
| 11 | Exit | |

## 🧠 Concepts Used

- `struct` and `class` design (`Item`, `StackNode`, `QueueNode`, `InventoryManager`)
- Singly linked list with dynamic memory
- Stack (LIFO) for undo
- Queue (FIFO) for scheduled item use
- Sorting a linked list

## 📁 Project Structure

```
Game-Inventory-Management/
├── game.cpp
└── README.md
```

## 🚀 How to Run

```bash
git clone https://github.com/AHMEDALI-G/Game-Inventory-Management-.git
cd Game-Inventory-Management-
g++ game.cpp -o game_inventory
./game_inventory
```

## 🛠️ Tech Stack

![C++](https://img.shields.io/badge/C++-00599C?style=flat&logo=cplusplus&logoColor=white)

## 👨‍💻 Author

**Ahmed Ali** · BS Computer Science, Riphah International University
GitHub: [@AHMEDALI-G](https://github.com/AHMEDALI-G)
