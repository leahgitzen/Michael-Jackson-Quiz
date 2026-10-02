#include "Question.h"
#include <iostream>
using namespace std;

// clears answers
Question::Question() : prompt(""), points(0) {
    answers.clear();
}

// gets prompt
string Question::getPrompt() const {
    return prompt;
}

// gets points
int Question::getPoints() const {
    return points;
}

// gets the number of answers
int Question::getNumAnswers() const {
    return answers.size();
}

// sets prompt
void Question::setPrompt(string prompt) {
    this->prompt = prompt;
}

// sets points
void Question::setPoints(int points) {
    this->points = points;
}

// adds answers
void Question::addAnswer(answer a) {
    answers.push_back(a);
}

// makes the questions correct or incorrect
void Question::addAnswer(string text, bool correct) {
    answers.push_back({text, correct});
}

// removes an answer
bool Question::removeAnswer(int index) {
    if (index < 0 || index >= answers.size()) {
        return false;
    }
    answers.erase(answers.begin() + index);
    return true;
}

// removes an answer
bool Question::removeAnswer(string text) {
    bool removed = false;
    for (int i = 0; i < answers.size(); ++i) {
        if (answers[i].text == text) {
            answers.erase(answers.begin() + i);
            --i;
            removed = true;
        }
    }
    return removed;
}

// clears answers
void Question::clearAnswers() {
    answers.clear();
}

// makes a correct answer
bool Question::isCorrect(int index) {
    if (index < 0 || index >= answers.size()) {
        return false;
    }
    return answers[index].correct;
}

// makes a correct answer
bool Question::isCorrect(string text) {
    for (answer &a : answers) {
        if (a.text == text && a.correct) {
            return true;
        }
    }
    return false;
}

// overloads operators
ostream& operator << (ostream& outs, const Question& q) {
    outs << q.prompt << endl;
    // Print the answers with letter numbering (a. b. c. etc)
    char letter = 'a';
    for (const answer& a : q.answers) {
        outs << letter << ". " << a.text << endl;
        // Go to the next letter
        letter = char(int(letter) + 1);
    }
    return outs;
}