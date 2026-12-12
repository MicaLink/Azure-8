# Azure-8 Technical Specification v0.0.2

Projet : Azure-8

Version : v0.0.2-alpha

Statut : Historique

Type : Fondation Avancée

Version suivante : v0.0.3

---

## Présentation

Azure-8 est la première architecture officielle
du projet AzureEngine.

Azure-8 est un processeur 8 bits conçu comme
une plateforme simple, documentée et évolutive
destinée à l'apprentissage, à l'expérimentation
et au développement rétro.

La version v0.0.2 introduit :

- adressage mémoire 16 bits
- système de pile
- Stack Pointer
- registre FLAGS
- outils avancés de débogage

---

## Architecture CPU

### Registres Utilisateur

A       8 bits
B       8 bits
C       8 bits
D       8 bits

FLAGS   8 bits

### Registres Système

PC      16 bits
SP      16 bits

---

## Mémoire

RAM :

64 Ko

Organisation :

0000h
↓
FFFFh

Taille totale :

65536 octets

### Lecture et Écriture Mémoire

Fonctions disponibles :

Read8()
Write8()

Read16()
Write16()

### Format 16 Bits

Azure-8 utilise :

Little Endian

Exemple :

1234h

Mémoire :

0000h = 34h
0001h = 12h

---

## Pile

Zone réservée :

STACK_BOTTOM = FE00h
STACK_TOP    = FFFFh

Pile :

FE00h
↓
FFFFh

Capacité :

512 octets

### Opérations de Pile

8 bits :

Push8()
Pop8()

16 bits :

Push16()
Pop16()

### Stack Pointer

Registre :

SP

Taille :

16 bits

Valeur après Reset :

FFFFh

Pile descendante :

Push :

Écriture
↓
SP--

Pop :

SP++
↓
Lecture

### Protection de Pile

Erreurs détectées :

Stack Overflow
Stack Underflow

Actions :

Arrêt immédiat du CPU

---

## FLAGS

Taille :

8 bits

Organisation :

Bit 0 : Zero Flag
Bit 1 : Carry Flag
Bit 2 : Negative Flag
Bit 3 : Overflow Flag

Bits 4 à 7 réservés

### Fonctions FLAGS

SetFlag()
ClearFlag()

IsFlagSet()
GetFlags()

UpdateZeroFlag()
UpdateCarryFlag()

UpdateNegativeFlag()
UpdateOverflowFlag()

---

## Cycle CPU

Cycle d'exécution :

Fetch
↓
Decode
↓
Execute

Lecture opcode :

FetchByte()

Décodage :

switch(opcode)

---

## Jeu d'Instructions

00h

NOP

Aucune opération.

---

FFh

HLT

Arrêt du processeur.

---

## ROM

Chargement :

ROM binaire

Validation :

nop.rom
halt.rom
invalid.rom

---

## Debug

Affichages :

PC
SP
FLAGS
OPCODE

Fonctions :

DumpStack()

DumpRegister()

DumpMemory()

---

## Exemple d'Exécution

ROM :

00
00
00
FF

Résultat :

ROM Loaded

PC=0000 SP=FFFF FLAGS=00 OPCODE=00
PC=0001 SP=FFFF FLAGS=00 OPCODE=00
PC=0002 SP=FFFF FLAGS=00 OPCODE=00
PC=0003 SP=FFFF FLAGS=00 OPCODE=FF

CPU HALTED

Execution Completed

---

## Validation

### Validation de la mémoire

[x] Read8()
[x] Write8()

[x] Read16()
[x] Write16()

### Validation de la pile

[x] Push8()
[x] Pop8()

[x] Push16()
[x] Pop16()

### Validation du pointeur de pile

[x] Overflow
[x] Underflow

### Validation des FLAGS

[x] Zero
[x] Carry
[x] Negative
[x] Overflow

### Validation du débogage

[x] DumpStack()
[x] DumpRegister()
[x] DumpMemory()

### ROMs

[x] nop.rom
[x] halt.rom
[x] invalid.rom

---

## Objectif v0.0.3

Introduction des premières instructions
de manipulation de données :

MOV
LOAD
STORE

Puis :

PUSH
POP

CALL
RET

Puis :

INC
DEC

ADD
SUB

CMP

JZ
JNZ

---

## Statut

Architecture :

Stable

Version :

v0.0.2-alpha

CPU :

8 bits

Mémoire :

64 Ko

Release : Publiée

Développement : Clôturé

État : Historique

Note historique :

Cette spécification a été rédigée avant la formalisation de la séparation AzureEngine / AzureLauncher.
