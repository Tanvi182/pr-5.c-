#include<iostream>
using namespace std;
class libraryItem{
    private:
    string title;
    string author;
    string dueDate;
    public:
    //Default Constructor
    libraryItem(){
        title = "";
        author = "";
        dueDate = "";
    }
    //Parameterized Constructor
    libraryItem(string newTitle, string newAuthor, string newdueDate){
        this->title = newTitle;
        this->author = newAuthor;
        this->dueDate = newdueDate;

    }
    // Virtual Destructor (important for polymorphism cleanup)
    virtual ~libraryItem() {}
    //Setter
    void setTitle(string newTitle) { this->title = newTitle; }
void setAuthor(string newAuthor) { this->author = newAuthor; }
void setDueDate(string newDueDate) { this->dueDate = newDueDate; }
    //Getter
    string getTitle() const{
        return this->title;
    }
    string getAuthor() const{
        return this->author;
    }
    string getdueDate() const{
        return this->dueDate;
    }
    //Virtual Functions
        virtual void checkOut() = 0;
        virtual void returnItem() = 0;
        virtual void displayDetails() const = 0;
    
};
    class book : public libraryItem{
        private:
        string ISBN;
        public:
        //Default Constructor
        book() : libraryItem("", "", ""), ISBN("") {}
        //Parameterized Constructor
        book(string newTitle, string newAuthor, string newdueDate, string isbn)
         : libraryItem(newTitle, newAuthor, newdueDate), ISBN(isbn){}

         void setISBN(string isbn) {  
            if (isbn.size() < 5) 
            throw invalid_argument("Invalid ISBN format!");
        ISBN = isbn;
 }

        //Implement pure virtual functions
        void checkOut() override{
            cout << " Book " << getTitle() << " Checking Out " << endl;
        }
        void returnItem() override{
            cout << " Book " << getTitle() << " Returned "  << endl << endl;
        }
        void displayDetails() const override{
            cout << " Book: " << getTitle() << " by " << getAuthor()
                << " Due " << getdueDate() 
                << " ISBN" << ISBN << endl;  
        }
    };
    class DVDs : public libraryItem{
        private:
        int duration;
        public:
            // Default Constructor 
            DVDs() : libraryItem("", "", ""), duration(0) {}
            //Parameterized Constructor
            DVDs(string newTitle, string newAuthor, string newdueDate, int newDuration)
            : libraryItem(newTitle, newAuthor, newdueDate), duration(newDuration){}

            void setDuration(int newDuration) {  
                if (newDuration <= 0) 
                throw invalid_argument("Duration must be positive: ");
                duration = newDuration;
            }

            //Implement pure virtual functions
        void checkOut() override{
            cout << " DVD: " << getTitle() << " Checking Out " << endl ;
        }
        void returnItem() override{
            cout << " DVD: " << getTitle() << " Returned " << endl << endl;
        }
        void displayDetails() const override{
            cout << "DVD: " << getTitle() << " by " << getAuthor()
                << " Due " << getdueDate() 
                << " Duration " << duration << " mins "<<  endl;  
        }
    };
    
    class magazine : public libraryItem{
        private:
        int issueNumber;
        public:
        // Default Constructor 
            magazine() : libraryItem("", "", ""), issueNumber(0) {}
        //Parameterized Constructor
        magazine(string newTitle, string newAuthor, string newdueDate, int newIssueNumber)
        : libraryItem(newTitle, newAuthor, newdueDate), issueNumber(newIssueNumber){}

        void setIssueNumber(int newIssueNumber) { 
            if (newIssueNumber <= 0) 
            throw invalid_argument("Issue number must be positive!");
        issueNumber = newIssueNumber;
         }
        
        //Implement pure virtual functions
        void checkOut() override{
            cout << " Magazine: " << getTitle() << " Cheecking Out " << endl;
        }
        void returnItem() override{
            cout << " Magazine: " << getTitle() << " Returned " << endl << endl;
        }
        void displayDetails() const override{
            cout << " Magazine: " << getTitle() << " by " << getAuthor()
            << " Due " << getdueDate()
            << " Issue Number " << issueNumber << endl;
        }
    };
int main(){
    try{
        const int MAX_ITEMS = 3;
        //polymorphic array
        libraryItem* libraryItems[MAX_ITEMS];
         // Dynamically allocate objects
        libraryItems[0] = new book("C++ Basics", "Bjarne Stroustrup", "2026-04-01", "123-456");
        libraryItems[1] = new DVDs("Inception", "Christopher Nolan", "2026-04-05", 148);
        libraryItems[2] = new magazine("Tech Monthly", "Editorial Team", "2026-04-10", 42);

        // Demonstrate polymorphism
        for (int i = 0; i < MAX_ITEMS; i++) {
            libraryItems[i]->checkOut();
            libraryItems[i]->returnItem();
            libraryItems[i]->displayDetails();

            cout << endl;
        }

        // Exception handling demo
        book badBook;
        badBook.setISBN("12");  // invalid ISBN → throws exception

        // Free memory
        for (int i = 0; i < MAX_ITEMS; i++) {
            delete libraryItems[i];
        }

    }
    catch (const invalid_argument& e) {
        cerr << "Error: " << e.what() << endl;
    }
     catch (...) {
        cerr << "An unexpected error occurred!" << endl;
    }

    return 0;
    
}