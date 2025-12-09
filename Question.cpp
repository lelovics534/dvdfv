#include "Question.h"
#include <vector>
Question::Question()
    : text(""), answers(4), correctIndex(0) {
}

Question::Question(const Question& Q)
{
    this->text = Q.text;
    for (int i = 0; i < Q.answers.size(); i++) {
        this->answers.push_back(Q.answers[i]);
    }

    this->correctIndex = Q.correctIndex;
}

const std::string& Question::getText() const {
    return text;
}

const std::vector<std::string>& Question::getAnswers() const {
    return answers;
}

int Question::getCorrectIndex() const {
    return correctIndex;
}

void Question::setText(const std::string& t) {
    text = t;
}

void Question::setAnswers(const std::vector<std::string>& ans) {
    answers = ans;
}

void Question::setCorrectIndex(int idx) {
    correctIndex = idx;
}
