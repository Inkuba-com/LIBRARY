#include <iostream>  // Enables console input and output (using cin and cout)
#include <string>    // Allows creating and manipulating text with the string data type
#include <vector>    // Provides dynamic arrays (vectors) that can grow or shrink in size
#include <ctime>     // Gives access to system time functions (often used to seed random numbers)
using namespace std; // Allows using standard library features without typing "std::" before them


enum Genre { fiction, nonfiction, periodical, biography, children };

string genreName(Genre g) {
    if (g == fiction)    return "fiction";
    if (g == nonfiction) return "nonfiction";
    if (g == periodical) return "periodical";
    if (g == biography)  return "biography";
    return "children";
}

// ---------------- DATE ----------------
class Date {
private:
    int day, month, year;
public:
    Date() {   // default: today's date from the computer clock
        time_t now = time(0);
        tm* t = localtime(&now);
        day = t->tm_mday;
        month = t->tm_mon + 1;
        year = t->tm_year + 1900;
    }
    Date(int d, int m, int y) { day = d; month = m; year = y; }
    int getDay() const { return day; }
    int getMonth() const { return month; }
    int getYear() const { return year; }
};

ostream& operator<<(ostream& out, const Date& d) {
    out << d.getDay() << "/" << d.getMonth() << "/" << d.getYear();
    return out;
}

// ---------------- BOOK ----------------
class Book { //Creates a class named Book
private:
    string isbn, title, author;
    int copyrightDate;
    bool checkedOut;
    Genre genre;
public:
    Book() {   // default constructor: an empty book
        isbn = ""; title = ""; author = "";
        copyrightDate = 0; genre = fiction; checkedOut = false;
    }
    Book(string i, string t, string a, int date, Genre g) {
        isbn = i; title = t; author = a;
        copyrightDate = date; genre = g; checkedOut = false;
    }

    string getIsbn() const { return isbn; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    int getCopyrightDate() const { return copyrightDate; }
    bool isCheckedOut() const { return checkedOut; }
    Genre getGenre() const { return genre; }

    void checkOut() { checkedOut = true; }
    void checkIn()  { checkedOut = false; }

    bool operator==(const Book& other) const { return isbn == other.isbn; }
    bool operator!=(const Book& other) const { return isbn != other.isbn; }
};

ostream& operator<<(ostream& out, const Book& b) {
    out << "Title:  " << b.getTitle() << endl;
    out << "Author: " << b.getAuthor() << endl;
    out << "ISBN:   " << b.getIsbn() << endl;
    out << "Genre:  " << genreName(b.getGenre()) << endl;
    return out;
}

// ---------------- PATRON ----------------
class Patron {
private:
    string userName, cardNumber;
    int owedFees;
public:
    Patron() { userName = ""; cardNumber = ""; owedFees = 0; }
    Patron(string name, string card, int fees) {
        userName = name; cardNumber = card; owedFees = fees;
    }
    string getUserName() const { return userName; }
    string getCardNumber() const { return cardNumber; }
    int getOwedFees() const { return owedFees; }
    bool owesFees() const { return owedFees > 0; }
    void setFees(int fees) { owedFees = fees; }
};

// ---------------- TRANSACTION ----------------
class Transaction {
public:
    Book book;
    Patron patron;
    string activity;   // "check out" or "check in"
    Date date;
    Transaction(Book b, Patron p, string act, Date d)
        : book(b), patron(p), activity(act), date(d) {}
};

// ---------------- LIBRARY ----------------
class Library { //Creates a class called Libary
private:
    vector<Book> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    int findBook(string isbn) const {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getIsbn() == isbn) return i;
        return -1;
    }
    int findPatron(string card) const {
        for (int i = 0; i < (int)patrons.size(); i++)
            if (patrons[i].getCardNumber() == card) return i;
        return -1;
    }

public:
    void addBook(Book b) { books.push_back(b); }
    void addPatron(Patron p) { patrons.push_back(p); }

    void checkOutBook(string isbn, string card) {
        int p = findPatron(card);
        int b = findBook(isbn);
        if (p == -1) { cout << "Error: patron not found." << endl; return; }
        if (b == -1) { cout << "Error: book not found." << endl; return; }
        if (patrons[p].owesFees()) {
            cout << "Error: " << patrons[p].getUserName() << " owes fees of "
                 << patrons[p].getOwedFees() << "." << endl;
            return;
        }
        if (books[b].isCheckedOut()) {
            cout << "Error: the book is already checked out." << endl;
            return;
        }
        books[b].checkOut();
        transactions.push_back(Transaction(books[b], patrons[p], "check out", Date()));
        cout << patrons[p].getUserName() << " checked out \""
             << books[b].getTitle() << "\"." << endl;
    }

    void checkInBook(string isbn, string card) { //A function that for Checkin in books
        
        int p = findPatron(card);
        int b = findBook(isbn);
        if (p == -1) { cout << "Error: patron not found." << endl; return; }
        if (b == -1) { cout << "Error: book not found." << endl; return; }
        if (!books[b].isCheckedOut()) {
            cout << "Error: the book is already on the shelf." << endl;
            return;
        }
        books[b].checkIn();
        transactions.push_back(Transaction(books[b], patrons[p], "check in", Date()));
        cout << patrons[p].getUserName() << " returned \""
             << books[b].getTitle() << "\"." << endl;
    }

    void setPatronFees(string card, int fees) {
        int p = findPatron(card);
        if (p == -1) { cout << "Error: patron not found." << endl; return; }
        patrons[p].setFees(fees);
        cout << "Fees updated." << endl;
    }

    vector<string> getPatronsWithFees() const {
        vector<string> names;
        for (int i = 0; i < (int)patrons.size(); i++)
            if (patrons[i].owesFees()) names.push_back(patrons[i].getUserName());
        return names;
    }

    void showBooks() const {
        for (int i = 0; i < (int)books.size(); i++) {
            cout << "\n" << books[i];
            cout << "Status: " << (books[i].isCheckedOut() ? "checked out" : "on the shelf") << endl;
        }
    }

    void showTransactions() const { //A function to show the transactions carried out
        if (transactions.size() == 0) cout << "No transactions yet." << endl;
        for (int i = 0; i < (int)transactions.size(); i++) {
            cout << transactions[i].date << "  "
                 << transactions[i].patron.getUserName() << "  "
                 << transactions[i].activity << "  \""
                 << transactions[i].book.getTitle() << "\"" << endl;
        }
    }
};

// ---------------- MAIN ----------------0
int main() {
    Library library;

    // Starting data (add more here if you like)
    library.addBook(Book("111-6", "1984", "George Orwell", 1949, fiction));
    library.addBook(Book("111-7", "To Kill a Mockingbird", "Harper Lee", 1960, fiction));
    library.addBook(Book("111-8", "The Great Gatsby", "F. Scott Fitzgerald", 1925, fiction));
    library.addBook(Book("111-9", "Pride and Prejudice", "Jane Austen", 1813, fiction));
    library.addBook(Book("111-10", "The Catcher in the Rye", "J.D. Salinger", 1951, fiction));
    library.addBook(Book("111-11", "The Hobbit", "J.R.R. Tolkien", 1937, fiction));
    library.addBook(Book("111-12", "Fahrenheit 451", "Ray Bradbury", 1953, fiction));
    library.addBook(Book("111-13", "Jane Eyre", "Charlotte Bronte", 1847, fiction));
    library.addBook(Book("111-14", "Brave New World", "Aldous Huxley", 1932, fiction));
    library.addBook(Book("111-15", "Wuthering Heights", "Emily Bronte", 1847, fiction));
    library.addBook(Book("111-16", "Moby-Dick", "Herman Melville", 1851, fiction));
    library.addBook(Book("111-17", "The Odyssey", "Homer", 1614, fiction));
    library.addBook(Book("111-18", "Crime and Punishment", "Fyodor Dostoevsky", 1866, fiction));
    library.addBook(Book("111-19", "The Brothers Karamazov", "Fyodor Dostoevsky", 1880, fiction));
    library.addBook(Book("111-20", "One Hundred Years of Solitude", "Gabriel Garcia Marquez", 1967, fiction));
    library.addBook(Book("111-21", "Charlotte's Web", "E.B. White", 1952, children));
    library.addBook(Book("111-22", "Matilda", "Roald Dahl", 1988, children));
    library.addBook(Book("111-23", "Charlie and the Chocolate Factory", "Roald Dahl", 1964, children));
    library.addBook(Book("111-24", "The Giving Tree", "Shel Silverstein", 1964, children));
    library.addBook(Book("111-25", "Where the Wild Things Are", "Maurice Sendak", 1963, children));
    library.addBook(Book("111-26", "The Very Hungry Caterpillar", "Eric Carle", 1969, children));
    library.addBook(Book("111-27", "Green Eggs and Ham", "Dr. Seuss", 1960, children));
    library.addBook(Book("111-28", "The Cat in the Hat", "Dr. Seuss", 1957, children));
    library.addBook(Book("111-29", "Harry Potter and the Sorcerer's Stone", "J.K. Rowling", 1997, children));
    library.addBook(Book("111-30", "The Lion, the Witch and the Wardrobe", "C.S. Lewis", 1950, children));
    library.addBook(Book("111-31", "Anne of Green Gables", "L.M. Montgomery", 1908, children));
    library.addBook(Book("111-32", "Little Women", "Louisa May Alcott", 1868, children));
    library.addBook(Book("111-33", "Peter Pan", "J.M. Barrie", 1911, children));
    library.addBook(Book("111-34", "Alice's Adventures in Wonderland", "Lewis Carroll", 1865, children));
    library.addBook(Book("111-35", "Winnie-the-Pooh", "A.A. Milne", 1926, children));
    library.addBook(Book("111-36", "The Little Prince", "Antoine de Saint-Exupery", 1943, children));
    library.addBook(Book("111-37", "James and the Giant Peach", "Roald Dahl", 1961, children));
    library.addBook(Book("111-38", "The BFG", "Roald Dahl", 1982, children));
    library.addBook(Book("111-39", "A Wrinkle in Time", "Madeleine L'Engle", 1962, children));
    library.addBook(Book("111-40", "Holes", "Louis Sachar", 1998, children));
    library.addBook(Book("111-41", "Sapiens", "Yuval Noah Harari", 2011, nonfiction));
    library.addBook(Book("111-42", "Educated", "Tara Westover", 2018, nonfiction));
    library.addBook(Book("111-43", "Thinking, Fast and Slow", "Daniel Kahneman", 2011, nonfiction));
    library.addBook(Book("111-44", "A Brief History of Time", "Stephen Hawking", 1988, nonfiction));
    library.addBook(Book("111-45", "The Immortal Life of Henrietta Lacks", "Rebecca Skloot", 2010, nonfiction));
    library.addBook(Book("111-46", "Into the Wild", "Jon Krakauer", 1996, nonfiction));
    library.addBook(Book("111-47", "In Cold Blood", "Truman Capote", 1966, nonfiction));
    library.addBook(Book("111-48", "Atomic Habits", "James Clear", 2018, nonfiction));
    library.addBook(Book("111-49", "The Power of Habit", "Charles Duhigg", 2012, nonfiction));
    library.addBook(Book("111-50", "Outliers", "Malcolm Gladwell", 2008, nonfiction));
    library.addBook(Book("111-51", "Silent Spring", "Rachel Carson", 1962, nonfiction));
    library.addBook(Book("111-52", "The Selfish Gene", "Richard Dawkins", 1976, nonfiction));
    library.addBook(Book("111-53", "Guns, Germs, and Steel", "Jared Diamond", 1997, nonfiction));
    library.addBook(Book("111-54", "The Sixth Extinction", "Elizabeth Kolbert", 2014, nonfiction));
    library.addBook(Book("111-55", "Cosmos", "Carl Sagan", 1980, nonfiction));
    library.addBook(Book("111-56", "The Wright Brothers", "David McCullough", 2015, nonfiction));
    library.addBook(Book("111-57", "Unbroken", "Laura Hillenbrand", 2010, nonfiction));
    library.addBook(Book("111-58", "Bad Blood", "John Carreyrou", 2018, nonfiction));
    library.addBook(Book("111-59", "Freakonomics", "Steven D. Levitt", 2005, nonfiction));
    library.addBook(Book("111-60", "The Art of War", "Sun Tzu", 1910, nonfiction));
    library.addBook(Book("111-61", "Steve Jobs", "Walter Isaacson", 2011, biography));
    library.addBook(Book("111-62", "Becoming", "Michelle Obama", 2018, biography));
    library.addBook(Book("111-63", "Long Walk to Freedom", "Nelson Mandela", 1994, biography));
    library.addBook(Book("111-64", "I Am Malala", "Malala Yousafzai", 2013, biography));
    library.addBook(Book("111-65", "The Autobiography of Malcolm X", "Malcolm X", 1965, biography));
    library.addBook(Book("111-66", "Alexander Hamilton", "Ron Chernow", 2004, biography));
    library.addBook(Book("111-67", "Einstein: His Life and Universe", "Walter Isaacson", 2007, biography));
    library.addBook(Book("111-68", "Team of Rivals", "Doris Kearns Goodwin", 2005, biography));
    library.addBook(Book("111-69", "I Know Why the Caged Bird Sings", "Maya Angelou", 1969, biography));
    library.addBook(Book("111-70", "Night", "Elie Wiesel", 1956, biography));
    library.addBook(Book("111-71", "The Glass Castle", "Jeannette Walls", 2005, biography));
    library.addBook(Book("111-72", "Born a Crime", "Trevor Noah", 2016, biography));
    library.addBook(Book("111-73", "Shoe Dog", "Phil Knight", 2016, biography));
    library.addBook(Book("111-74", "Leonardo da Vinci", "Walter Isaacson", 2017, biography));
    library.addBook(Book("111-75", "John Adams", "David McCullough", 2001, biography));
    library.addBook(Book("111-76", "Open", "Andre Agassi", 2009, biography));
    library.addBook(Book("111-77", "Kitchen Confidential", "Anthony Bourdain", 2000, biography));
    library.addBook(Book("111-78", "When Breath Becomes Air", "Paul Kalanithi", 2016, biography));
    library.addBook(Book("111-79", "Bossypants", "Tina Fey", 2011, biography));
    library.addBook(Book("111-80", "Yes Please", "Amy Poehler", 2014, biography));
    library.addBook(Book("111-81", "National Geographic", "Various", 2023, periodical));
    library.addBook(Book("111-82", "Time Magazine", "Various", 2023, periodical));
    library.addBook(Book("111-83", "The Economist", "Various", 2023, periodical));
    library.addBook(Book("111-84", "Scientific American", "Various", 2023, periodical));
    library.addBook(Book("111-85", "Nature", "Various", 2023, periodical));
    library.addBook(Book("111-86", "The Atlantic", "Various", 2023, periodical));
    library.addBook(Book("111-87", "Wired", "Various", 2023, periodical));
    library.addBook(Book("111-88", "Forbes", "Various", 2023, periodical));
    library.addBook(Book("111-89", "Harvard Business Review", "Various", 2023, periodical));
    library.addBook(Book("111-90", "Popular Science", "Various", 2023, periodical));
    library.addBook(Book("111-91", "Rolling Stone", "Various", 2023, periodical));
    library.addBook(Book("111-92", "Vogue", "Various", 2023, periodical));
    library.addBook(Book("111-93", "Sports Illustrated", "Various", 2023, periodical));
    library.addBook(Book("111-94", "Architectural Digest", "Various", 2023, periodical));
    library.addBook(Book("111-95", "Smithsonian Magazine", "Various", 2023, periodical));
    library.addBook(Book("111-96", "MIT Technology Review", "Various", 2023, periodical));
    library.addBook(Book("111-97", "New Scientist", "Various", 2023, periodical));
    library.addBook(Book("111-98", "Foreign Affairs", "Various", 2023, periodical));
    library.addBook(Book("111-99", "Psychology Today", "Various", 2023, periodical));
    library.addBook(Book("111-100", "The Lancet", "Various", 2023, periodical));
    library.addBook(Book("111-101", "Dune", "Frank Herbert", 1965, fiction));
    library.addBook(Book("111-102", "The Catch-22", "Joseph Heller", 1961, fiction));
    library.addBook(Book("111-103", "Slaughterhouse-Five", "Kurt Vonnegut", 1969, fiction));
    library.addBook(Book("111-104", "Beloved", "Toni Morrison", 1987, fiction));
    library.addBook(Book("111-105", "The Grapes of Wrath", "John Steinbeck", 1939, fiction));

    library.addPatron(Patron("Boris", "C-001", 40));
    library.addPatron(Patron("Alice", "C-002", 0));
    library.addPatron(Patron("charlie", "C-003", 0));
    library.addPatron(Patron("Grace", "C-004", 20));
    library.addPatron(Patron("Liam", "C-005", 0));
    library.addPatron(Patron("Emma", "C-006", 15));
    library.addPatron(Patron("Noah", "C-007", 0));
    library.addPatron(Patron("Olivia", "C-008", 0));
    library.addPatron(Patron("Ethan", "C-009", 30));
    library.addPatron(Patron("Ava", "C-010", 0));
    library.addPatron(Patron("Lucas", "C-011", 0));
    library.addPatron(Patron("Sophia", "C-012", 10));
    library.addPatron(Patron("Mason", "C-013", 0));
    library.addPatron(Patron("Isabella", "C-014", 0));
    library.addPatron(Patron("Logan", "C-015", 25));
    library.addPatron(Patron("Mia", "C-016", 0));
    library.addPatron(Patron("James", "C-017", 0));
    library.addPatron(Patron("Charlotte", "C-018", 5));
    library.addPatron(Patron("Benjamin", "C-019", 0));
    library.addPatron(Patron("Amelia", "C-020", 0));
    library.addPatron(Patron("Jacob", "C-021", 40));
    library.addPatron(Patron("Harper", "C-022", 0));
    library.addPatron(Patron("Michael", "C-023", 0));
    library.addPatron(Patron("Evelyn", "C-024", 15));
    library.addPatron(Patron("Elijah", "C-025", 0));
    library.addPatron(Patron("Abigail", "C-026", 0));
    library.addPatron(Patron("Daniel", "C-027", 20));
    library.addPatron(Patron("Emily", "C-028", 0));
    library.addPatron(Patron("Matthew", "C-029", 0));
    library.addPatron(Patron("Elizabeth", "C-030", 10));
    library.addPatron(Patron("Henry", "C-031", 0));
    library.addPatron(Patron("Mila", "C-032", 0));
    library.addPatron(Patron("Jackson", "C-033", 35));
    library.addPatron(Patron("Ella", "C-034", 0));
    library.addPatron(Patron("Sebastian", "C-035", 0));
    library.addPatron(Patron("Avery", "C-036", 5));
    library.addPatron(Patron("Aiden", "C-037", 0));
    library.addPatron(Patron("Sofia", "C-038", 0));
    library.addPatron(Patron("Samuel", "C-039", 20));
    library.addPatron(Patron("Camila", "C-040", 0));
    library.addPatron(Patron("David", "C-041", 0));
    library.addPatron(Patron("Aria", "C-042", 15));
    library.addPatron(Patron("Joseph", "C-043", 0));
    library.addPatron(Patron("Scarlett", "C-044", 0));
    library.addPatron(Patron("Carter", "C-045", 30));
    library.addPatron(Patron("Victoria", "C-046", 0));
    library.addPatron(Patron("Owen", "C-047", 0));
    library.addPatron(Patron("Madison", "C-048", 10));
    library.addPatron(Patron("Wyatt", "C-049", 0));
    library.addPatron(Patron("Luna", "C-050", 0));
    library.addPatron(Patron("John", "C-051", 25));
    library.addPatron(Patron("Chloe", "C-052", 0));
    library.addPatron(Patron("Jack", "C-053", 0));
    library.addPatron(Patron("Penelope", "C-054", 5));
    library.addPatron(Patron("Luke", "C-055", 0));
    library.addPatron(Patron("Layla", "C-056", 0));
    library.addPatron(Patron("Jayden", "C-057", 40));
    library.addPatron(Patron("Riley", "C-058", 0));
    library.addPatron(Patron("Dylan", "C-059", 0));
    library.addPatron(Patron("Zoey", "C-060", 15));
    library.addPatron(Patron("Grayson", "C-061", 0));
    library.addPatron(Patron("Nora", "C-062", 0));
    library.addPatron(Patron("Levi", "C-063", 20));
    library.addPatron(Patron("Lily", "C-064", 0));
    library.addPatron(Patron("Isaac", "C-065", 0));
    library.addPatron(Patron("Eleanor", "C-066", 10));
    library.addPatron(Patron("Gabriel", "C-067", 0));
    library.addPatron(Patron("Hannah", "C-068", 0));
    library.addPatron(Patron("Julian", "C-069", 35));
    library.addPatron(Patron("Lillian", "C-070", 0));
    library.addPatron(Patron("Mateo", "C-071", 0));
    library.addPatron(Patron("Addison", "C-072", 5));
    library.addPatron(Patron("Anthony", "C-073", 0));
    library.addPatron(Patron("Aubrey", "C-074", 0));
    library.addPatron(Patron("Jaxon", "C-075", 20));
    library.addPatron(Patron("Ellie", "C-076", 0));
    library.addPatron(Patron("Lincoln", "C-077", 0));
    library.addPatron(Patron("Stella", "C-078", 15));
    library.addPatron(Patron("Joshua", "C-079", 0));
    library.addPatron(Patron("Natalie", "C-080", 0));
    library.addPatron(Patron("Christopher", "C-081", 30));
    library.addPatron(Patron("Zoe", "C-082", 0));
    library.addPatron(Patron("Andrew", "C-083", 0));
    library.addPatron(Patron("Leah", "C-084", 10));
    library.addPatron(Patron("Theodore", "C-085", 0));
    library.addPatron(Patron("Hazel", "C-086", 0));
    library.addPatron(Patron("Caleb", "C-087", 25));
    library.addPatron(Patron("Violet", "C-088", 0));
    library.addPatron(Patron("Ryan", "C-089", 0));
    library.addPatron(Patron("Aurora", "C-090", 5));
    library.addPatron(Patron("Asher", "C-091", 0));
    library.addPatron(Patron("Savannah", "C-092", 0));
    library.addPatron(Patron("Nathan", "C-093", 40));
    library.addPatron(Patron("Audrey", "C-094", 0));
    library.addPatron(Patron("Thomas", "C-095", 0));
    library.addPatron(Patron("Brooklyn", "C-096", 15));
    library.addPatron(Patron("Leo", "C-097", 0));
    library.addPatron(Patron("Bella", "C-098", 0));
    library.addPatron(Patron("Isaiah", "C-099", 20));
    library.addPatron(Patron("Claire", "C-100", 0));
    library.addPatron(Patron("Charles", "C-101", 0));
    library.addPatron(Patron("Skylar", "C-102", 10));
    library.addPatron(Patron("Josiah", "C-103", 0));
    library.addPatron(Patron("Lucy", "C-104", 0));


    cout << "Welcome to the Library!" << endl;

    string choice;
    while (true) {
        cout << "\n1. Show books    2. Check out    3. Check in" << endl;
        cout << "4. Set fees      5. Who owes fees    6. Transactions    0. Exit" << endl;
        cout << "Your choice: ";
        if (!(cin >> choice) || choice == "0") break;

        string card, isbn;
        if (choice == "1") {
            library.showBooks();
        } else if (choice == "2") {
            cout << "Card number: "; cin >> card;
            cout << "Book ISBN: ";   cin >> isbn;
            library.checkOutBook(isbn, card);
        } else if (choice == "3") {
            cout << "Card number: "; cin >> card;
            cout << "Book ISBN: ";   cin >> isbn;
            library.checkInBook(isbn, card);
        } else if (choice == "4") {
            int fees;
            cout << "Card number: "; cin >> card;
            cout << "New fees: ";    cin >> fees;
            if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); cout << "Please type a number." << endl; }
            else library.setPatronFees(card, fees);
        } else if (choice == "5") {
            vector<string> names = library.getPatronsWithFees();
            if (names.size() == 0) cout << "Nobody owes fees." << endl;
            for (int i = 0; i < (int)names.size(); i++) cout << names[i] << endl;
        } else if (choice == "6") {
            library.showTransactions();
        } else {
            cout << "Please choose from the menu." << endl;
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}
