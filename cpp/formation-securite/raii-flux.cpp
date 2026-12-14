#include <fstream>
#include <iostream>
#include <stdexcept>

void ecrireFichier()
{
    std::ofstream fichier("test.txt");

    std::cout << "Fichier ouvert\n";

    fichier << "Ligne 1\n";

    throw std::runtime_error("Erreur volontaire");

    fichier << "Ligne 2\n";
}

void test_1()
{
    try
    {
        ecrireFichier();
    }
    catch (const std::exception& e)
    {
        std::cout << "Exception capturee : "
                  << e.what() << '\n';
    }

    std::cout << "Fin du programme\n";
}

class TracedOfstream : public std::ofstream
{
public:
    explicit TracedOfstream(const std::string& filename)
        : std::ofstream(filename)
    {
        std::cout << "Ouverture du fichier : "
                  << filename << '\n';
    }

    ~TracedOfstream()
    {
        std::cout << "Destructeur TracedOfstream\n";

        if (is_open())
        {
            std::cout << "Le fichier est encore ouvert, "
                      << "il va etre ferme.\n";
        }
    }
};

void traitement()
{
    TracedOfstream fichier("test.txt");

    fichier << "Bonjour\n";

    throw std::runtime_error("Erreur volontaire");
}

void test_2()
{
    try
    {
        traitement();
    }
    catch (const std::exception& e)
    {
        std::cout << "Exception : "
                  << e.what() << '\n';
    }
}

int main(int argc, char** arvg)
{
  // Scenatio 1
  test_1();

  // Scenatio 2
  // test_2();

  return 0;
}
