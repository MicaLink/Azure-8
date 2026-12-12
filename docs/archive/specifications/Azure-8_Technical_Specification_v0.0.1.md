# Azure-8 Technical Specification v0.0.1

Projet : Azure-8

Version : v0.0.1-alpha

Statut : Historique

Type : Fondation

Version suivante : v0.0.2

## Objectif

Valider le noyau de Azure-8.

La version v0.0.1 a pour unique objectif
de permettre l'exécution d'instructions
depuis une ROM binaire.

## Lot A — CPU

[✓] Structure CPU

Registres :

[x] A
[x] B
[x] C
[x] D

[x] PC
[x] SP
[x] FLAGS

[x] Reset()

Statut :

TERMINÉ

## Lot B — Mémoire

[✓] RAM 64 Ko

[✓] Read8()

[✓] Write8()

Statut :

TERMINÉ

## Lot C — Fetch

[✓] FetchByte()

Statut :

TERMINÉ

## Lot D — Decode

[✓] Décodage opcode

[✓] Switch opcode

Statut :

TERMINÉ

## Lot E — Execute

Instructions supportées :

[✓] NOP (00h)

[✓] HLT (FFh)

[✓] Gestion opcode inconnu

Statut :

TERMINÉ

## Lot F — Boucle CPU

[✓] Step()

[✓] Run()

[✓] Arrêt sur HLT

Statut :

TERMINÉ

## Lot G — ROM

[✓] Chargement ROM

[✓] Lecture binaire

[✓] Chargement mémoire

[✓] ROM test fonctionnelle

Statut :

TERMINÉ

## Lot H — Debug

[✓] Affichage PC

[✓] Affichage OPCODE

[✓] Affichage erreurs

[✓] Message CPU HALTED

Statut :

TERMINÉ

## Lot I — Documentation

[✓] Azure-8 Technical Specification v0.0.1

[✓] AzureEngine Roadmap v0.0.1

[✓] Build.md

[✓] CodingStyle.md

[✓] Contributing.md

Statut :

TERMINÉ

## Lot J — Infrastructure

[✓] Dépôt AzureEngine

[✓] Structure src/

[✓] build/

[✓] roms/

[✓] docs/

[✓] Configuration VS Code

Statut :

TERMINÉ

## Historique des tâches pré-release

[x] README.md

[x] LICENSE

[x] Architecture.md

[x] Ajouter plusieurs ROM de test

    [x] nop.rom
    [x] halt.rom
    [x] invalid.rom

[x] Nettoyage du code

[x] Vérification warnings MSVC

## Validation

Tests validés :

[✓] ROM chargée

[✓] Exécution NOP

[✓] Exécution HLT

[✓] Avancement PC

[✓] Arrêt CPU

[✓] Gestion opcode inconnu

## Exemple Fonctionnel

ROM :

00
00
00
FF

Résultat :

ROM Loaded

PC=0000 OPCODE=00
PC=0001 OPCODE=00
PC=0002 OPCODE=00
PC=0003 OPCODE=FF

CPU HALTED

Execution Completed

## État Historique Avant Publication

Le projet est prêt pour un premier push GitHub
après ajout :

- README.md
- LICENSE
- Architecture.md

Une fois ces trois fichiers ajoutés :

TAG :
v0.0.1-alpha

## Objectif de la Version Suivante

v0.0.2

- Read16()
- Write16()
- Stack
- Push8()
- Pop8()
- Push16()
- Pop16()

Préparation des futures instructions :

CALL
RET
PUSH
POP

Note historique :

Cette spécification a été rédigée avant la formalisation
de la séparation AzureEngine / AzureLauncher.
