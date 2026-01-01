#include "CLI.h"
#include "SearchEngine.h"


int main() {
  SearchEngine engine;
  CLI cli(engine);
  cli.start();
  return 0;
}
