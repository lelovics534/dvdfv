#pragma once
#include <list>
#include <string>
#include <vector>
#include "Question.h"

std::list<Question> loadQuestionsFromCsv(const std::string& fileName);
