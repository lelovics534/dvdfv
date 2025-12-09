#pragma once

#include <string>
#include <vector>

class Question {
private:
    std::string text;                 // otázka
    std::vector<std::string> answers; // 4 odpovede
    int correctIndex;                 // 0–3

public:
    Question();

    Question(const Question& Q);

    // Gettre
    const std::string& getText() const;
    const std::vector<std::string>& getAnswers() const;
    int getCorrectIndex() const;

    // Settre
    void setText(const std::string& t);
    void setAnswers(const std::vector<std::string>& ans);
    void setCorrectIndex(int idx);
};
