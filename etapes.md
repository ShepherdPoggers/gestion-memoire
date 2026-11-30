Fais ton labo en deux versions. Termine d’abord la traduction **sans TLB** et valide les 1 000 résultats avec `correct.txt`. Ajoute ensuite le **TLB avec remplacement LRU**. Les adresses physiques et les valeurs doivent rester identiques après l’ajout du TLB.

## 1. Lire les adresses et extraire la page et l’offset

Dans `main`, ouvre `adresses.txt` et lis les entiers dans `adresseLogique` avec `while (fichier >> adresse)`. Ton dossier contient `adresses.txt`, avec deux `d`, même si le PDF écrit `adresses.txt`. Si CLion ne trouve pas le fichier, règle le répertoire de travail de la configuration d’exécution sur la racine du projet.

Garde les appels à `createMask` du squelette et applique les masques à des entiers non signés. Le masque de page sélectionne les bits 8 à 15, puis `>> 8` les ramène en bas.

```cpp
const unsigned adresse16 = static_cast<unsigned>(adresse) & 0xFFFFu;
const unsigned page = (adresse16 & createMask(8, 15)) >> 8;
const unsigned offset = adresse16 & createMask(0, 7);
```

Affiche temporairement `page` et `offset` pour vérifier ces cas avant de continuer.

| Adresse lue | Page | Offset |
| ---: | ---: | ---: |
| 255 | 0 | 255 |
| 256 | 1 | 0 |
| 65 536 | 0 | 0 |
| 16 916, première adresse du fichier | 66 | 20 |

## 2. Charger les pages et traduire les adresses sans TLB

Dans les déclarations de `main`, remplace `memPhysique[256]` par un tableau de **65 536 octets**. Garde `tablePage[256][2]` avec le numéro du frame dans la colonne `0` et le bit de présence dans la colonne `1`. Ajoute `prochainFrame = 0` et `defautsPage = 0`. Ouvre `simuleDisque.bin` une fois en mode binaire.

Traite une adresse à la fois, de l’extraction jusqu’à l’écriture du résultat. Pour chaque adresse :

1. **Vérifie `tablePage[page][1]`.** Si le bit vaut `1`, récupère le frame dans `tablePage[page][0]`.
2. **Si le bit vaut `0`, charge la page.** Déplace-toi dans le disque avec `seekg(page * 256)`, puis utilise `read` pour copier **256 octets** dans la RAM à partir de `prochainFrame * 256`. Après une lecture réussie, inscris le frame dans la table, mets le bit de présence à `1` et incrémente `prochainFrame` et `defautsPage`.
3. **Calcule l’adresse physique** avec `frame * 256 + offset`. Lis ensuite l’octet à `memPhysique[adressePhysique]`.

Le squelette propose `fct_SignedByte(page, offset)` pour lire un octet sur disque. Remplace cette logique par le chargement de la page entière à l’étape 2. Le PDF exige que l’octet retourné soit lu en RAM à l’étape 3.

**Vérification à la main.** Pour `16916`, tu charges la page `66` depuis l’octet `16896` du disque dans le frame `0`. L’adresse physique vaut `0 × 256 + 20 = 20`, et la valeur lue vaut `0`. Si tu traites ensuite l’adresse `16916` une deuxième fois, elle doit reprendre le frame `0` et ton compteur doit rester à **un seul défaut de page**.

## 3. Écrire et vérifier le fichier de sortie

Pour chaque adresse, produis une ligne au format du PDF. Voici un exemple réel du fichier d’entrée.

```text
Virtuelle : 18295    Physique : 2423    Valeur dec : -35    Valeur bin : 1101 1101
```

Interprète l’octet comme une valeur entre `0` et `255` pour créer les 8 bits avec `std::bitset<8>`. Pour le décimal signé, conserve la valeur si elle est inférieure à `128`. Sinon, soustrais `256`. Par exemple, `221` donne `-35`.

`correct.txt` utilise des libellés anglais et contient seulement les trois valeurs numériques. Compare donc, dans l’ordre, **l’adresse virtuelle, l’adresse physique et la valeur décimale signée**. Tu devrais obtenir **1 000 lignes concordantes** et **244 défauts de page**.

## 4. Ajouter le TLB de 16 entrées et le remplacement LRU

Chaque entrée du TLB garde une `page`, un `frame`, un indicateur de validité et l’indice de sa dernière utilisation. L’indice de l’adresse dans ta boucle suffit pour suivre l’ordre des accès.

- **Succès TLB.** Récupère directement le frame, actualise l’indice de dernière utilisation et incrémente `succesTLB`.
- **Échec TLB.** Passe par la table de pages avec la logique de l’étape 2, même si la page est déjà en RAM. Ajoute ensuite la paire page–frame au TLB. Prends une entrée libre si possible. Sinon, remplace celle dont l’indice de dernière utilisation est le plus ancien.

Pour tester le LRU, demande les pages `0` à `15`, puis `0`, puis `16`. La page `1` doit sortir du TLB, puisque tu viens de réutiliser la page `0`. Si tu redemandes `1`, tu dois avoir **un échec TLB** et retrouver son frame dans la table de pages, **sans nouveau défaut de page**.

Calcule les taux avec `100.0 * compteur / nombreAdresses`. Une simulation indépendante sur les fichiers fournis donne **244 défauts de page (24,4 %)** et **55 succès TLB (5,5 %)**. Les 1 000 triplets correspondent à `correct.txt`.

## 5. Préparer la remise

Teste la version finale sous Linux et ajoute des commentaires qui expliquent le chargement d’une page et le choix de l’entrée à remplacer dans le TLB. Pour le rapport d’équipe, prévois une page titre, une courte introduction, une méthodologie qui suit les étapes ci-dessus, une section résultats et discussion avec les deux taux et les difficultés rencontrées, puis une conclusion. La remise électronique est prévue le **10 décembre 2026 à 19 h**.

[Énoncé du laboratoire](<../../OneDrive/Documents/Uni/Session 2/systemes_exploitation/Laboratoire 3/Labo3_2026_01.pdf>)
