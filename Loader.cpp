#include "Loader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <list>


std::list <Question> loadQuestionsFromCsv(const std::string& fileName) {
    std::list <Question> list;
    std::ifstream file(fileName);

    if (!file.is_open()) {
        std::cerr << "Nepodarilo sa otvorit subor: " << fileName << std::endl;
        return list;
    }

    std::string line;
    while (std::getline(file, line)) {

        if (line.empty())
            continue;

        std::stringstream ss(line);
        std::string field;
        std::vector<std::string> fields;

        while (std::getline(ss, field, ',')) {
            fields.push_back(field);
        }

        if (fields.size() != 6) {
            std::cerr << "Preskakujem nespravny riadok: " << line << std::endl;
            continue;
        }

        Question q;
        q.setText(fields[0]);
        q.setAnswers({ fields[1], fields[2], fields[3], fields[4] });

        try {
            q.setCorrectIndex(std::stoi(fields[5]));
        }
        catch (...) {
            std::cerr << "Chyba pri parse spravnej odpovede: " << line << std::endl;
            continue;
        }

        list.push_back(q);
    }

    return list;
}