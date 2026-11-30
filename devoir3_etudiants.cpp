////////////////////////////////////////////////////////////////
// devoir3.cpp
// Créé par: Sara Séguin
// Date: 16 novembre 2026
// CE FICHIER N'EST PAS EXHAUSTIF, IL DONNE SIMPLEMENT DES EXEMPLES ET UNE CERTAINE STRUCTURE.À Vous de modifier.
////////////////////////////////////////////////////////////////

#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <sstream>
#include <vector>
#include <bitset>
#include <fstream>
#include <string>

#define PAGE_t 256 // Taille d'une page (256 bytes)

////////////////////////////////////////////////////////////////
// Cette fonction retourne la valeur du byte signé
// Créé par:
// Date:
// Modifié par:
// Description:
////////////////////////////////////////////////////////////////
int fct_SignedByte(int cadre, int offset, int memoirePrincipal[][PAGE_t])
{
	int octet = memoirePrincipal[cadre][offset];
	return octet >= 128 ? octet - 256 : octet;
}

////////////////////////////////////////////////////////////////
// Cette fonction créé un masque afin de lire les bits nécessaires. NE PAS MODIFIER ET UTILISER TEL QUEL DANS LE MAIN
// Créé par: Sara Séguin
// Modifié par:
// Description:
////////////////////////////////////////////////////////////////
unsigned createMask(unsigned a, unsigned b)
{

	unsigned r = 0;
	for (unsigned i = a; i <= b; i++)
	{
		r |= 1 << i;
	}
	return r;
}

//////////////////////
//////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////
// PROGRAMME PRINCIPAL
//////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////
int main()
{
	// Initialisation et déclarations
	int memPhysique[256][PAGE_t] = {0}; // Mémoire physique
	int adressePhysique[1000] = {0};	// Adresses Physiques
	int tablePage[256][2] = {0};		// Table de page
	std::vector<int> adresseLogique;	// Adresses Logiques

	// Lire le fichier d'adresses à traduire
	std::ifstream fichier("adresses.txt");

	if (!fichier)
	{
		std::cerr << "Impossible d'ouvrir adresses.txt\n";
		return 1;
	}

	int adresse;
	while (fichier >> adresse)
	{
		adresseLogique.push_back(adresse);
	}

	// Traduire l'adresse physique en adresse logique
	// 1. Traduire l'entier en bits

	// Stocker les nombres binaires dans un vecteur
	std::vector<int> bits_offset, bits_page; // Un vecteur pour les bits de page et un autre pour les bits d'offset

	// Crééer un masque pour lire juste les bits 0 à 7 (offset)
	unsigned r = 0;
	r = createMask(0, 7);

	// Créer un masque pour lire juste les bits 8 à 15 (page)
	unsigned r2 = 0;
	r2 = createMask(8, 15);

	// Boucler sur les 1000 adresses
	for (int i = 0; i < adresseLogique.size(); i++)
	{
		std::bitset<16> page;
		std::bitset<16> offset;

		// Traduire en bits
		std::bitset<16> A = adresseLogique[i];

		offset = A & std::bitset<16>(r);
		page = (A & std::bitset<16>(r2)) >> 8;

		// Vecteurs de page et d'offset

		bits_page.push_back(std::stoi(page.to_string(), nullptr, 2));
		bits_offset.push_back(std::stoi(offset.to_string(), nullptr, 2));
	}

	// Table de pages
	// Une adresse à la fois, vérifier si elle est dans la table de page
	int prochainCadre = 0;

	for (int i = 0; i < bits_page.size(); i++)
	{
		int page = bits_page[i];
		int offset = bits_offset[i];

		if (tablePage[page][1] != 1)
		{
			std::ifstream disque("simuleDisque.bin", std::ios::binary);
			if (!disque)
			{
				throw std::runtime_error("Impossible d'ouvrir simuleDisque.bin");
			}

			unsigned char tampon[PAGE_t];
			disque.seekg(page * PAGE_t, std::ios::beg);

			if (!disque.read(reinterpret_cast<char *>(tampon), PAGE_t))
			{
				throw std::runtime_error("Erreur de lecture de la page");
			}

			for (int j = 0; j < PAGE_t; j++)
			{
				memPhysique[prochainCadre][j] = tampon[j];
			}

			tablePage[page][0] = prochainCadre;
			tablePage[page][1] = 1;
			prochainCadre++;
		}

		// Calcul de l'adresse physique
		int cadre = tablePage[page][0];
		adressePhysique[i] = cadre * PAGE_t + offset;
		int valeur = memPhysique[cadre][offset];
	}
	std::ofstream sortie("resultats.txt");

	for (int i = 0; i < bits_page.size(); i++)
	{
		// Construire en bits et traduire en décimal

		// Obtenir la valeur du byte signé
		int cadre = tablePage[bits_page[i]][0];
		int valeur = fct_SignedByte(cadre, bits_offset[i], memPhysique);

		sortie << "Virtuelle : " << adresseLogique[i]
			   << " Physique : " << adressePhysique[i]
			   << " Valeur dec : " << valeur
			   << " Valeur bin : " << std::bitset<8>(static_cast<unsigned char>(valeur))
			   << '\n';
	}
	sortie.close();
	return 0;
}
