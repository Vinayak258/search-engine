#ifndef CLI_H
#define CLI_H

#include "SearchEngine.h"

class CLI {
public:
  CLI(SearchEngine &engine);
  void start();

private:
  SearchEngine &searchEngine;
  void handleInput(const std::string &input);
};

#endif // CLI_H
