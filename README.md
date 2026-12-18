# Cafe Menu Manager

A simple console program in C++ for managing a cafe menu. I made it as an individual project for a Data Structures course.

Menu items are stored in a **dynamic array**. When the array is full, it automatically doubles in size.

## Features

- Add, display, update and delete menu items
- Search an item by name (shows a message if it is not found)
- Sort the menu by price (bubble sort, written by hand)
- Summary: total value, average, highest and lowest price, available and sold-out counts
- Filter items by category
- Show sold-out items

## How it works

Each item is a `MenuItem` struct (ID, name, category, price, availability). A `MenuManager` class holds the dynamic array and keeps track of two numbers:

- `size`: how many items are stored
- `capacity`: how many slots are allocated

## Build and run

```
g++ -std=c++11 -o cafe_menu_manager cafe_menu_manager.cpp
./cafe_menu_manager
```

On Windows, run `cafe_menu_manager.exe` instead.

## Possible improvements

- Input validation (for example, when a letter is typed instead of a number)
- Save and load the menu from a file
