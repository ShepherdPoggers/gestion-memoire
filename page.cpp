#include <charconv>
#include <iostream>
#include <string>
#include <system_error>
#include <bitset>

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

    std::bitset<16> bits(valeur);
    int gauche = (valeur >> 8) & 0xFF;
    int droite = valeur & 0xFF;
    std::cout << valeur << " sur 16 bits est : " << bits << std::endl;
    std::cout << "Numéro de page : " << gauche << " | " << std::bitset<8>(gauche) << std::endl;
    std::cout << "Offeset : " << droite << " | " << std::bitset<8>(droite) << std::endl; 

    return 0;
}
