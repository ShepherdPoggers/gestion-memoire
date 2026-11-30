#include <charconv>
#include <iostream>
#include <string>
#include <system_error>
#include <bitset>

unsigned createMask(unsigned a, unsigned b)
{

    unsigned r = 0;
    for (unsigned i = a; i <= b; i++)
    {
        r |= 1 << i;
    }
    return r;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage : " << argv[0] << " UINT\n";
        return 1;
    }

    const std::string argument = argv[1];
    unsigned int valeur = 0;
    const auto resultat = std::from_chars(
        argument.data(), argument.data() + argument.size(), valeur);

    if (resultat.ec != std::errc{} ||
        resultat.ptr != argument.data() + argument.size())
    {
        std::cerr << "Erreur : UINT doit être un entier non signé valide.\n";
        return 1;
    }

    unsigned r = 0;
    r = createMask(0, 7);

    // Créer un masque pour lire juste les bits 8 à 15 (page)
    unsigned r2 = 0;
    r2 = createMask(8, 15);
    int page = 0;
    int offset = 0;

    // Traduire en bits
    int A = valeur;

    offset = (A & r);
    page = (A & r2) >> 8;

    // ETC...

    // Vecteurs de page et d'offset
    // ETC...

    // Vecteurs de page et d'offset

    std::cout << (page) << " | " << std::bitset<8>(page) << std::endl;
    std::cout << (offset) << " | " << std::bitset<8>(offset) << std::endl;
    return 0;
}
