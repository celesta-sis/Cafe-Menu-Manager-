#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct MenuItem {
	int itemID;
	string itemName;
	string category;
	float price;
	bool isAvailable;
};

class MenuManager {
private:
	MenuItem* menuItems;
	int size;
	int capacity;

	void resize() {
		int newCapacity = 2 * capacity;
		MenuItem* temp = new MenuItem[newCapacity];
		for (int i = 0; i < size; i++) {
			temp[i] = menuItems[i];
		}
		delete[] menuItems;
		menuItems = temp;
		capacity = newCapacity;
		cout << "(Array resized. New capacity: " << capacity << ")\n";
	}
public: 
	MenuManager() {
		capacity = 2;
		size = 0; 
		menuItems = new MenuItem[capacity];
	}
	~MenuManager() {
		delete[] menuItems;
	}
	MenuManager(const MenuManager&) = delete;
	MenuManager& operator=(const MenuManager&) = delete;

	int getSize() const { return size; }

	bool insertItem(const MenuItem& newItem) {
		if (findByID(newItem.itemID) != -1) {
			cout << "Error: an item with ID " << newItem.itemID << " already exist.\n";
			return false;
		}
		if (size == capacity) {
			resize();
		}
		menuItems[size] = newItem;
		size++;
		return true;
	}

	int findByID(int id) const {
		for (int i = 0; i < size; i++) {
			if (menuItems[i].itemID == id) return i;
		}
		return -1;
	}

	int searchByName(const string& targetName) const {
		for (int i = 0; i < size; i++) {
			if (menuItems[i].itemName == targetName) return i;
		}
		return -1;
	}

	void printItem(int i) const {
		cout << left << setw(6) << menuItems[i].itemID
			<< setw(20) << menuItems[i].itemName
			<< setw(14) << menuItems[i].category
			<< "RM " << fixed << setprecision(2) << setw(8) << menuItems[i].price
			<< (menuItems[i].isAvailable ? "Available" : "SOLD OUT") << "\n";
	}

	void printHeader() const {
		cout << left << setw(6) << "ID" << setw(20) << "Name"
			<< setw(14) << "Category" << setw(11) << "Price" << "Status\n";
		cout << string(60, '-') << "\n";
	}
	
	void displayAll() const {
		if (size == 0) {
			cout << "This menu is empty.\n";
			return;
		}
		printHeader();
		for (int i = 0; i < size; i++) {
			printItem(i);
		}
	}

	void updatePrice(int index, float newPrice) {
		menuItems[index].price = newPrice;
	}

	void updateAvailibality(int index, bool availible) {
		menuItems[index].isAvailable = availible;
	}

	void deleteItem(int index) {
		for (int i = index; i < size - 1; i++) {
			menuItems[i] = menuItems[i + 1];
		}
		size--;
	}
	
	void sortByPrice() {
		for (int pass = 0; pass < size - 1; pass++) {
			bool swapped = false;
			for (int i = 0; i < size - 1 - pass; i++) {
				if (menuItems[i].price > menuItems[i + 1].price) {
					MenuItem temp = menuItems[i];
					menuItems[i] = menuItems[i + 1];
					menuItems[i + 1] = temp;
					swapped = true;
				}
			}
			if (!swapped) break;
		}
	}

	void showSummary() const {
		if (size == 0) {
			cout << "No data to summarise.\n";
			return;
		}
		float total = 0;
		int highest = 0, lowest = 0, availableCount = 0;
		for (int i = 0; i < size; i++) {
			total += menuItems[i].price;
			if (menuItems[i].price > menuItems[highest].price) highest = i;
			if (menuItems[i].price < menuItems[lowest].price) lowest = i;
			if (menuItems[i].isAvailable) availableCount++;
		}
		cout << fixed << setprecision(2);
		cout << "Total items        : " << size << "\n";
		cout << "Total menu value   : RM " << total << "\n";
		cout << "Average price      : RM " << total / size << "\n";
		cout << "Highest price      : " << menuItems[highest].itemName
			<< " (RM " << menuItems[highest].price << ")\n";
		cout << "Lowest price       : " << menuItems[lowest].itemName
			<< " (RM " << menuItems[lowest].price << ")\n";
		cout << "Available items    : " << availableCount << "\n";
		cout << "Sold-out items     : " << size - availableCount << "\n";
	}

	void filterByCategory(const string& cat) const {
		int count = 0;
		for (int i = 0; i < size; i++) {
			if (menuItems[i].category == cat) {
				printItem(i);
				count++;
			}
		}
		if (count == 0) {
			cout << "No items found in category \"" << cat << "\".\n";
		}
		else {
			cout << count << " item(s) in category \"" << cat << "\".\n";
		}
	}

	void showSoldOut() const {
		int count = 0;
		for (int i = 0; i < size; i++) {
			if (!menuItems[i].isAvailable) {
				if (count == 0) printHeader();
				printItem(i);
				count++;
			}
		}
		if (count == 0)
			cout << "ALL items are available:).\n";
	}

	void showItemAt(int index) const {
		printHeader();
		printItem(index);
	}
};

void showMenu() {
	cout << "\n++++++ CAFE MENU MANAGER +++++\n"
		<< "1. Add item\n"
		<< "2. Display all items\n"
		<< "3. Search item by name\n"
		<< "4. Update item\n"
		<< "5. Delete item\n"
		<< "6. Sort menu by price\n"
		<< "7. Show summary\n"
		<< "8. Filter by category\n"
		<< "9. Show sold-out items\n"
		<< "0. Exit\n";
}

int main() {
	MenuManager manager;
	int choice;

	do {
		showMenu();
		cout << "Enter choice: ";
		cin >> choice;
		cin.ignore(); 

		switch (choice) {
		case 1: {
			MenuItem item;
			char avail;
			cout << "ItemID: ";
			cin >> item.itemID;
			cin.ignore();
			cout << "Item name: ";
			getline(cin, item.itemName);
			cout << "Category (e.g. Beverage, Snack, Dessert): ";
			getline(cin, item.category);
			cout << "Price (RM): ";
			cin >> item.price;
			cout << "Is it available? (y/n): ";
			cin >> avail;
			item.isAvailable = (avail == 'y' || avail == 'Y');
			manager.insertItem(item);
			cout << "Item has been added successfully.\n";
			break;
		}
		case 2: 
			manager.displayAll();
			break;

		case 3: {
			string name;
			cout << "Enter the name of the item to search: ";
			getline(cin, name);
			int index = manager.searchByName(name);
			if (index == -1) {
				cout << "Item " << name << " was not found.\n";
			}
			else {
				cout << "Item found:\n";
				manager.showItemAt(index);
			}
			break;
		}
		case 4: {
			int id;
			cout << "Enter ID of the item to update: ";
			cin >> id;
			int index = manager.findByID(id);
			if (index == -1) {
				cout << "There is no item with ID " << id << ".\n";
			}
			else {
				int sub;
				cout << "1. Update price\n2. Update availability\n";
				cout << "Choose: ";
				cin >> sub;
				if (sub == 1) {
					float newPrice;
					cout << "New price (RM): ";
					cin >> newPrice;
					manager.updatePrice(index, newPrice);
					cout << "Price has been updated.\n";
				}
				else if (sub == 2) {
					char avail;
					cout << "Is it available now? (y/n): ";
					cin >> avail;
					manager.updateAvailibality(index, avail == 'y' || avail == 'Y');
					cout << "Availability has been updated.\n";
				}
				else {
					cout << "Invalid option. PLEASE TRY AGAIN.\n";
				}
			}
			break;
		}
		case 5: {
			int id;
			cout << "Enter ID of the item to delete: ";
			cin >> id;
			int index = manager.findByID(id);
			if (index == -1) {
				cout << "No item with ID " << id << " was found.\n";
			}
			else {
				manager.deleteItem(index);
				cout << "Item deleted.\n";
			}
			break;
		}
		case 6: 
			manager.sortByPrice();
			cout << "Menu sorted by price (low to high).\n";
			manager.displayAll();
			break;
		case 7:
			manager.showSummary();
			break;
		case 8: {
			string cat;
			cout << "Enter category to filter: ";
			getline(cin, cat);
			manager.filterByCategory(cat);
			break;
		}
		case 9: 
			manager.showSoldOut();
			break;
		case 0:
			cout << "BYE BYE!\n";
			break;
		default:
			cout << "Invalid Choice.....PLEASE TRY AGAIN......\n";
		}
	} while (choice != 0);

	return 0; 
}