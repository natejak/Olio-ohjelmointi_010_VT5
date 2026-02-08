#include <iostream>
#include <string>

using namespace std;

/* =========================
   SUBSCRIBER (Seuraaja)
=========================*/
class Subscriber {
private:
    string name;

public:
    // Pointer to the next subscriber in the linked list
    Subscriber* next;

    // Constructor
    Subscriber(string n) {
        name = n;
        next = nullptr;
    }

    // Returns subscriber name
    string getName() {
        return name;
    }

    // Called when a notification is received
    void update(string message) {
        cout << name << " received message: " << message << endl;
    }
};


/* =========================
   NOTIFIER (Notifikaattori)
=========================*/
class Notifier {
private:
    // Head (first element) of the linked list
    Subscriber* subscribers;

public:
    // Constructor
    Notifier() {
        subscribers = nullptr;
    }

    // Adds a subscriber to the beginning of the list
    void add(Subscriber* s) {
        s->next = subscribers;
        subscribers = s;
    }

    // Removes a subscriber from the list
    void remove(Subscriber* s) {
        // If list is empty, do nothing
        if (subscribers == nullptr) return;

        // If first element is the one to remove
        if (subscribers == s) {
            subscribers = subscribers->next;
            return;
        }

        // Search for the previous element
        Subscriber* temp = subscribers;

        while (temp->next != nullptr) {
            if (temp->next == s) {
                temp->next = temp->next->next;
                return;
            }
            temp = temp->next;
        }
    }

    // Prints all subscriber names
    void print() {
        Subscriber* temp = subscribers;

        while (temp != nullptr) {
            cout << temp->getName() << endl;
            temp = temp->next;
        }
    }

    // Sends a message to all subscribers
    void notify(string message) {
        Subscriber* temp = subscribers;

        while (temp != nullptr) {
            temp->update(message);
            temp = temp->next;
        }
    }
};


/* =========================
   MAIN PROGRAM
=========================*/
int main() {

    // Create notifier
    Notifier notifier;

    // Create subscribers
    Subscriber s1("Ania");
    Subscriber s2("Mikko");
    Subscriber s3("Kaju");

    // Add subscribers
    notifier.add(&s1);
    notifier.add(&s2);
    notifier.add(&s3);

    cout << "Subscribers:" << endl;
    notifier.print();

    cout << "\nSending message:\n";
    notifier.notify("Hello followers!");

    cout << "\nRemoving Mikko...\n";
    notifier.remove(&s2);

    cout << "\nSubscribers:" << endl;
    notifier.print();

    return 0;
}
