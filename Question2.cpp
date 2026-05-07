#include <iostream>
#include <stdexcept>
using namespace std;

class Question {
protected:
    string text;
    double marks;
public:
    Question (const string& t = "", double score = 0): text(t), marks(score) {}
    virtual ~Question() {}
    virtual void displayInfo () const = 0;
    virtual string getType () const  = 0;
    virtual double getMarks () { return this->marks; }
};

class EssayQuestion: public Question {
private:
    int length;
public:
    EssayQuestion(const string& t = "", double score = 0, int l = 0): Question(t, score), length(l) {}
    string getType () const override { return "Essay"; }
    void setText (const string& t) { text = t; }
    void setMarks (double m) { marks = m; }
    void displayInfo () const override {
        cout << "Question " << "[" << marks << "]: " << text << endl
        << "Word Limit: " << this->length << endl;
    }

};

class MCQQuestion: public Question {
private:
    const int minOptions = 2;
    const int maxOptions = 5;
    string* options;
    int numberOfOptions;
    string correct;
public:
    MCQQuestion() { options = nullptr; }
    MCQQuestion (const string& t, double score, int size, const string* s, const string& correctAns): Question(t, score), numberOfOptions(size), correct(correctAns) {
        if (this->numberOfOptions > maxOptions || this->numberOfOptions < minOptions) { throw "Invalid range of options!"; }
        else {
            options = new string [numberOfOptions];
            for (int i = 0; i < this->numberOfOptions; i++) { options[i] = s[i]; }
        }
        bool found = false;
        for (int i = 0; i < this->numberOfOptions; i++) {
            if (this->correct == options[i]) {
                found = true;
                break;
            }
        }
        if (!found) { throw "Answer is not in the options!"; }
    } 
    string getType () const override { return "MCQ"; }
    void displayInfo () const override {
        cout << "Question " << "[" << marks << "]: " << text << endl;
        for (int i = 0; i < this->numberOfOptions; i++) { cout << i+1 << ") " << options[i] << endl; }
        cout << "Correct Answer: " << this->correct << endl;
    }
};

class QuestionPaper {
private:
    static const int MAX_QUESTIONS = 10;
    Question** questions;
    int questionCount;
    
public:
    QuestionPaper() : questionCount(0) {
        questions = new Question*[MAX_QUESTIONS];
        for (int i = 0; i < MAX_QUESTIONS; i++) {
            questions[i] = nullptr;
        }
    }
    ~QuestionPaper() {
        for (int i = 0; i < questionCount; i++) {
            delete questions[i];
        }
        delete[] questions;
    }
    void addQuestion(Question* q) {
        if (questionCount < MAX_QUESTIONS) {
            questions[questionCount] = q;
            questionCount++;
            cout << "Added " << q->getType() << " question to the paper" << endl;
        }
        else {
            cout << "Question paper is full!" << endl;
        }
    }
    void showAllQuestions() const {
        if (questionCount == 0) {
            cout << "No questions added yet!" << endl;
        } 
        for (int i = 0; i < questionCount; i++) { questions[i]->displayInfo(); }
    }
};

int main() {
    QuestionPaper paper;
    Question* q1 = new EssayQuestion("Explain the concept of inheritance in OOP.", 10, 300);
    paper.addQuestion(q1);
    string optionsForQ2[4] = {"Inheritance", "Encapsulation", "Virtual Functions", "Abstraction"};
    try {
        Question* q2 = new MCQQuestion("Which of the following is a polymorphic feature in OOP?", 5, 4, optionsForQ2, "Virtual Functions"); 
        paper.addQuestion(q2);
    }
    catch (const char* msg) {
        cout << "Error: " << msg << endl;
    }
    catch (...) {
        cout << "An unknown error occurred!" << endl;
    }
    paper.showAllQuestions();
    return 0;
}