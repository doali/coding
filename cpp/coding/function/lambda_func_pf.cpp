// std::function est un conteneur générique pouvant stocker :
// - un pointeur de fonction ;
// - une lambda ;
// - un foncteur (objet avec operator()) ;
// - le résultat de std::bind.

#include <functional>
#include <iostream>
#include <string>

typedef int(*f)(int, int);

int add(int a, int b)
{
  return a + b;
}

int main(int argc, char **argv)
{
  if (argc != 3) {
    std::cout << "Donner 2 arguments" << std::endl;
    return 0;
  }

  std::cout << __func__ << std::endl;

  int a = std::stoi(argv[1]);
  int b = std::stoi(argv[2]);

  f f_add = add;
  std::cout << f_add(a, b) << std::endl;

  int res = ([](int pa, int pb) -> int {
    return add(pa, pb);
  })(a, b);

  std::cout << res << std::endl;

  std::function<int(int, int)> s_f = [](int pa, int pb) {
    return pa + pb;
  };

  int s_res = s_f(a, b);

  std::cout << s_res << std::endl;

  s_f = add;

  s_res = s_f(a, b);

  std::cout << s_res << std::endl;

  return 0;
}
