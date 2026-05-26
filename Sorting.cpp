#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

class RadixSort {
private:
    vector<int> numbers; 

    int getMax() {
        int maxVal = numbers[0];
        for (int num : numbers) {
            if (num > maxVal) maxVal = num;
        }
        return maxVal;
    }

    void countingSort(int place) {
        int size = numbers.size();
        vector<int> output(size);
        int count[10] = {0};

        
        for (int num : numbers) {
            int digit = (num / place) % 10;
            count[digit]++;
        }

        
        for (int i = 1; i < 10; i++) {
            count[i] += count[i - 1];
        }

        
        for (int i = size - 1; i >= 0; i--) {
            int digit = (numbers[i] / place) % 10;
            output[count[digit] - 1] = numbers[i];
            count[digit]--;
        }

        
        for (int i = 0; i < size; i++) {
            numbers[i] = output[i];
        }
    }

public:
    RadixSort(const vector<int>& initialNumbers) : numbers(initialNumbers) {}

    void addNumber(int num) {
        numbers.push_back(num);
    }

    void sort() {
        int maxVal = getMax();
        for (int place = 1; maxVal / place > 0; place *= 10) {
            countingSort(place);
        }
    }

    void displayNumbers() const {
        for (int num : numbers) {
            cout << num << " ";
        }
        cout << endl;
    }
};

int main() {
    vector<int> initialNumbers = {170, 45, 75, 90, 802, 24, 2, 66};
    RadixSort sorter(initialNumbers);

    cout << "Initial List:" << endl;
    sorter.displayNumbers();

    char choice;
    do {
        int newNum;
        cout << "Do you want to add a number to the list? (y/n): ";
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            cout << "Enter a number: ";
            cin >> newNum;
            sorter.addNumber(newNum);
        }
    } while (choice == 'y' || choice == 'Y');

    cout << "\nBefore Sorting:" << endl;
    sorter.displayNumbers();

    sorter.sort();

    cout << "\nAfter Sorting:" << endl;
    sorter.displayNumbers();

    cout << "\nProgram ended." << endl;
    return 0;
}
