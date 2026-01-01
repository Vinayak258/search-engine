#include <dirent.h>
#include <iostream>
#include <string>


int main() {
  DIR *dir;
  struct dirent *ent;
  if ((dir = opendir(".")) != NULL) {
    while ((ent = readdir(dir)) != NULL) {
      std::cout << ent->d_name << "\n";
    }
    closedir(dir);
  } else {
    std::cerr << "Could not open directory";
    return 1;
  }
  return 0;
}
