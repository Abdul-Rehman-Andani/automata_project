#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Tape symbols
// '1' = COIN1, '2' = COIN2
// 'P' = PRODUCT
// 'e' = END
// 'X' = SPENT/MARKED
// '_' = BLANK

string symName(char c) {
    switch(c) {
        case '1': return "COIN(1)";
        case '2': return "COIN(2)";
        case 'P': return "PRODUCT";
        case 'e': return "END";
        case 'X': return "SPENT";
        case '_': return "BLANK";
        default:  return "UNKNOWN";
    }
}

struct Product {
    string name;
    int price;
};

struct Tape {
    vector<char> cells;
    int head = 0;

    void init(vector<char> input) {
        cells = input;
        cells.push_back('_');
        head = 0;
    }

    char read() {
        return cells[head];
    }

    void write(char c) {
        cells[head] = c;
    }

    void moveRight() {
        head++;
        if (head >= (int)cells.size())
            cells.push_back('_');
    }

    void moveLeft() {
        if (head > 0)
            head--;
    }
};

enum TMState {
    SCAN,
    FIND1,
    FIND2,
    CHECK,
    ACCEPT,
    STUCK
};

void runTM(vector<char> input) {

    Tape tape;
    tape.init(input);

    TMState state = SCAN;
    int step = 0;

    cout << "\n========================================\n";
    cout << "       TURING MACHINE TAPE TRACE\n";
    cout << "========================================\n\n";

    while (state != ACCEPT && state != STUCK) {

        step++;

        char sym = tape.read();
        char writeSym = sym;
        string move = "";
        string note = "";

        switch(state) {

        case SCAN:

            if (sym == '1' || sym == '2') {
                tape.moveRight();
                move = "RIGHT";
            }

            else if (sym == 'P') {
                tape.write('X');
                writeSym = 'X';

                tape.moveLeft();
                move = "LEFT";

                state = FIND1;
            }

            else if (sym == 'e') {
                tape.write('X');
                writeSym = 'X';

                tape.moveLeft();
                move = "LEFT";

                state = CHECK;
            }

            else if (sym == 'X') {
                tape.moveRight();
                move = "RIGHT";
            }

            else {
                move = "HALT";
                state = STUCK;
            }

            break;

        case FIND1:

            if (sym == '1') {

                tape.write('X');
                writeSym = 'X';

                tape.moveLeft();
                move = "LEFT";

                state = FIND2;
            }

            else if (sym == '2') {

                tape.write('X');
                writeSym = 'X';

                tape.moveRight();

                while (tape.read() == 'X')
                    tape.moveRight();

                move = "RIGHT";

                state = SCAN;
            }

            else if (sym == 'X') {
                tape.moveLeft();
                move = "LEFT";
            }

            else {
                move = "HALT";
                state = STUCK;
            }

            break;

        case FIND2:

            if (sym == '1' || sym == '2') {

                tape.write('X');
                writeSym = 'X';

                tape.moveRight();

                while (tape.read() == 'X')
                    tape.moveRight();

                move = "RIGHT";

                state = SCAN;
            }

            else if (sym == 'X') {
                tape.moveLeft();
                move = "LEFT";
            }

            else {
                move = "HALT";
                state = STUCK;
            }

            break;

        case CHECK:

            if (sym == 'X' || sym == '_') {

                move = "HALT";
                note = " --> ACCEPT";

                state = ACCEPT;
            }

            else if (sym == '1' || sym == '2') {

                move = "HALT";
                note = " --> STUCK";

                state = STUCK;
            }

            else {
                tape.moveLeft();
                continue;
            }

            break;

        default:
            state = STUCK;
        }

        cout << "Step " << step
             << ": Read " << symName(sym)
             << " -> Write " << symName(writeSym)
             << " -> Move " << move
             << note << "\n";
    }

    cout << "\n========================================\n";

    if (state == ACCEPT)
        cout << "RESULT: ACCEPT - Transaction Valid!\n";
    else
        cout << "RESULT: STUCK - Invalid Transaction!\n";

    cout << "========================================\n";
}

int main() {

    vector<char> tape;
    int credit = 0;
    int choice;

    vector<Product> products = {
        {"Coke", 2},
        {"Pepsi", 2},
        {"Chips", 2},
        {"Chocolate", 2},
        {"Sprite", 2},
        {"Water Bottle", 2}
    };

    cout << "========================================\n";
    cout << "      VENDING MACHINE SIMULATOR\n";
    cout << "        (Turing Machine)\n";
    cout << "========================================\n";

    while(true) {

        cout << "\nCurrent Credit: " << credit << "\n";

        cout << "\nAvailable Products\n";
        cout << "---------------------------------\n";

        for(int i = 0; i < products.size(); i++) {
            cout << i + 1 << ". "
                 << products[i].name
                 << " ("
                 << products[i].price
                 << " Credits)\n";
        }

        cout << "---------------------------------\n";

        cout << "\n1. Insert Coin (1 Credit)";
        cout << "\n2. Insert Coin (2 Credits)";
        cout << "\n3. Buy Product";
        cout << "\n4. End Transaction";
        cout << "\nChoose: ";

        cin >> choice;

        if(choice == 1) {

            credit += 1;
            tape.push_back('1');

            cout << "\n>> Coin(1) Inserted";
            cout << "\n>> Credit = " << credit << "\n";
        }

        else if(choice == 2) {

            credit += 2;
            tape.push_back('2');

            cout << "\n>> Coin(2) Inserted";
            cout << "\n>> Credit = " << credit << "\n";
        }

        else if(choice == 3) {

            int productChoice;

            cout << "\nSelect Product Number: ";
            cin >> productChoice;

            if(productChoice < 1 ||
               productChoice > products.size()) {

                cout << "Invalid Product!\n";
                continue;
            }

            Product selected =
                products[productChoice - 1];

            if(credit >= selected.price) {

                credit -= selected.price;

                cout << "\n>> "
                     << selected.name
                     << " Dispensed Successfully!\n";

                cout << ">> Cost: "
                     << selected.price
                     << " Credits\n";

                cout << ">> Remaining Credit: "
                     << credit << "\n";

                tape.push_back('P');
            }
            else {

                cout << "\n>> NOT ENOUGH CREDIT!\n";
                cout << ">> "
                     << selected.name
                     << " requires "
                     << selected.price
                     << " credits.\n";

                tape.push_back('P');
                tape.push_back('e');

                runTM(tape);
                return 0;
            }
        }

        else if(choice == 4) {

            tape.push_back('e');

            cout << "\nEnding Transaction...\n";
            break;
        }

        else {
            cout << "\nInvalid Choice!\n";
        }
    }

    runTM(tape);

    return 0;
}