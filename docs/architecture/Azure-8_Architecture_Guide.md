# Azure-8 Architecture Guide

> Projet : **Azure-8**
>
> Document : **Guide d'Architecture**
>
> Version : **1.0**
>
> Statut : **Officiel**
>
> Public cible : **Développeurs et contributeurs**
>
> Version du module : **v0.0.4**

---

## Introduction

Ce document décrit l'organisation interne du projet Azure‑8.

Son objectif est d'aider les développeurs à comprendre :

La structure du projet

Les responsabilités de chaque composant

Le flux d'exécution

Les règles d'évolution du code

Le processus d'ajout de fonctionnalités

Contrairement aux spécifications techniques, ce document explique l'architecture logicielle du projet et la manière dont ses composants collaborent.

---

## Principes d'Architecture

Azure‑8 repose sur cinq principes fondamentaux :

Simplicité

Lisibilité

Modularité

Testabilité

Documentation

Chaque évolution doit respecter ces principes.

---

## Vue d'Ensemble

Architecture logique :

                     ROM
                      │
                      ▼
             +----------------+
             |    Emulator    |
             |  (LoadROM)     |
             +--------+-------+
                      │
          +-----------+-----------+
          │                       │
          ▼                       ▼
    +-----------+ <----------> +-----------+
    |    CPU    |              |  Memory   |
    +-----------+              +-----------+
          │
          ▼
    +-------------------------------+
    | Stack Mechanism               |
    | (SP + Push/Pop + Memory)      |
    +-------------------------------+

Remarque :

Le ROM Loader n'est pas implémenté comme un composant logiciel distinct.
Le chargement des ROMs est assuré par la fonction Emulator::LoadROM().

Le mécanisme de pile n'est pas implémenté comme une classe autonome.
La pile est réalisée conjointement par le registre SP, les fonctions Push8(),
Pop8(), Push16(), Pop16() du CPU et l'espace mémoire associé.

---

## Organisation du Dépôt

    Azure-8/

    ├── assets/
    ├── docs/
    ├── roms/
    ├── samples/
    ├── src/
    ├── tests/
    ├── tools/

    ├── README.md
    ├── CHANGELOG.md
    ├── LICENSE
    └── azure8.module.json

---

## Source Code

L'intégralité du moteur est située dans :

src/

---

## Structure

    src/

    ├── Azure8/
    │   ├── CPU.cpp
    │   ├── CPU.h
    │   ├── Memory.cpp
    │   ├── Memory.h
    │   ├── Emulator.cpp
    │   ├── Emulator.h
    │   │
    │   └── CPU/
    │       ├── CPUFlags.cpp
    │       ├── CPUFlags.h
    │       ├── CPUInstructions.cpp
    │       └── CPUInstructions.h
    │
    └── Core/
        └── Type.h

---

## Composant CPU

## Responsabilités du CPU

Le CPU est chargé de :

Lire les opcodes

Décoder les instructions

Exécuter les instructions

Mettre à jour les registres

Mettre à jour les FLAGS

---

## Fichiers du CPU

CPU.cpp

CPU.h

---

## Registres

### Utilisateur

A

B

C

D

---

### Système

PC

SP

FLAGS

---

## Cycle d'Exécution

Chaque instruction suit :

FETCH

↓

DECODE

↓

EXECUTE

---

## Composant Memory

## Responsabilités de la mémoire

Le composant mémoire fournit :

Lecture mémoire

Écriture mémoire

Stockage ROM

Support pile

---

## Fichiers

Memory.cpp

Memory.h

---

## Adresse Mémoire

0x0000

↓

0xFFFF

---

## Taille

64 Ko

---

## Gestion de la Pile

La pile n'est pas implémentée dans une classe spécifique.

Elle est gérée par :

CPU

+

Memory

+

SP

---

## Fonctions

Push8()

Pop8()

Push16()

Pop16()

---

## Utilisation

PUSH

POP

CALL

RET

---

## Composant Emulator

## Responsabilités

L'émulateur orchestre l'ensemble du système.

---

## Fichiers de l'émulateur

Emulator.cpp

Emulator.h

---

## Fonctions Principales

Reset()

LoadROM()

Run()

---

## Flux de Démarrage

Créer Emulator

↓

Reset()

↓

LoadROM()

↓

Run()

---

## Chargement des ROMs

Les ROMs sont stockées dans :

roms/

---

## Processus

Lecture du fichier

↓

Chargement mémoire

↓

Initialisation CPU

↓

Exécution

---

## Jeu d'Instructions

Version actuelle :

v0.0.4

---

## Contrôle CPU

NOP

HLT

---

## Manipulation des Données

MOV

LOAD

STORE

---

## Gestion de Pile

PUSH

POP

CALL

RET

---

## Arithmétique

INC

DEC

ADD

SUB

---

## Comparaison

CMP

---

## Branchements

JMP

JZ

JNZ

---

## Ajouter une Nouvelle Instruction

Toute nouvelle instruction doit suivre la procédure suivante.

---

## Étape 1

Déclaration de l'instruction dans CPU.h

Implémentation dans CPUInstructions.cpp

Ajout du dispatch dans CPU.cpp

---

## Étape 2

Ajout dans Azure-8_Instruction_Set_vX.X.X.md

---

## Étape 3

Création d'une ROM dédiée :

roms/

Exemple :

newinstruction.rom

---

## Étape 4

Création d'un test dédié :

TestInstructionXXX.cpp

---

## Étape 5

Validation des tests

Build Debug

Build Release

---

## Architecture des Tests

Les tests sont séparés du moteur.

---

## Répertoire

tests/

---

## Catégories

### Infrastructure

TestCPU

TestMemory

TestStack

TestFlags

---

### Instructions

Un fichier par instruction.

Exemple :

TestInstructionADD.cpp

TestInstructionSUB.cpp

---

## Architecture des ROMs

Les ROMs sont organisées suivant leur objectif.

---

## Fondamentales

nop.rom

halt.rom

invalid.rom

---

## ROMs d'instructions

Une ROM par instruction.

---

## ROMs d'infrastructure

memory16.rom

stack8.rom

stack16.rom

---

## Règles de Développement

Toute modification du moteur doit respecter :

Code

↓

Tests

↓

ROM

↓

Documentation

Une fonctionnalité n'est considérée comme terminée que lorsque les quatre éléments sont présents.

---

## Critères de Qualité

Les nouvelles contributions doivent :

Préserver la lisibilité

Préserver la simplicité

Préserver les tests

Préserver la documentation

---

## Architecture Future

Azure‑8 est conçu pour s'intégrer à l'écosystème Azure.

Les évolutions prévues concernent notamment :

+ AzureLauncher
+ Azure8-SDK
+ Azure8-IDE
+ Outils avancés
+ Intégration avec les futurs modules Azure

Ces évolutions sont décrites dans :

Azure_Ecosystem_Architecture_v1.0.md

Elles ne doivent pas modifier l'architecture fondamentale du cœur Azure‑8.

---

## Documents Associés

+ Azure_Ecosystem_Architecture_v1.0.md
+ Azure-8_Module_Specification_v1.0.md
+ Azure-8_Architecture_Overview_v1.0.md
+ Azure-8_CPU_Architecture_v1.0.md

---

## Conclusion

L'architecture Azure‑8 repose sur un ensemble réduit de composants clairement séparés :

CPU

Memory

Stack

Emulator

ROMs

Tests

Cette organisation garantit un code simple à comprendre, facile à tester et facile à maintenir.

Le présent document constitue la référence architecturale destinée aux développeurs du projet Azure‑8.

---

## Fin du document

Azure-8_Architecture_Guide.md

Version : 1.0

Statut : Officiel
