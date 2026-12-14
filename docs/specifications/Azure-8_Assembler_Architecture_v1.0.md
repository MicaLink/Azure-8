# Azure-8 Assembler Architecture v1.0

Projet : Azure-8

Écosystème : AzureEngine

Document : Architecture de l'Assembleur

Version : 1.0

Statut : Draft

Cycle : v0.0.5

Type : Architecture Logicielle

---

## Introduction

Ce document définit l'architecture du premier assembleur officiel Azure‑8.

L'assembleur constitue le premier outil de développement de l'écosystème Azure destiné à produire des ROMs exécutables par le processeur Azure‑8.

L'objectif est de transformer un programme texte :

```text
programme.asm
```

en :

```text
programme.rom
```

compatible avec Azure‑8.

---

## Objectif Principal

Fournir une chaîne d'assemblage simple, lisible et maintenable permettant :

- l'analyse du code source ;
- la validation syntaxique ;
- l'encodage des instructions ;
- la génération de ROMs binaires ;
- la préparation du futur SDK Azure‑8.

---

## Philosophie

L'architecture de l'assembleur repose sur :

```text
Simplicité

Modularité

Lisibilité

Responsabilités séparées

Testabilité
```

Chaque composant possède une responsabilité unique.

---

## Vue d'Ensemble

Architecture générale :

```text
Source ASM

↓

Lexer

↓

Parser

↓

Encoder

↓

ROM Writer

↓

ROM Azure-8
```

---

## Pipeline d'Assemblage

### Étape 1 — Lecture

Entrée :

```text
programme.asm
```

Responsabilité :

```text
Lecture du fichier

Validation de l'encodage

Chargement en mémoire
```

Sortie :

```text
Texte source brut
```

---

### Étape 2 — Lexer

Responsabilité :

```text
Analyse lexicale
```

Transformation :

```text
Texte

↓

Tokens
```

Exemple :

Source :

```asm
LOAD A, 1000h
```

Résultat :

```text
TOKEN_LOAD

TOKEN_REGISTER_A

TOKEN_COMMA

TOKEN_ADDRESS_1000H
```

---

### Étape 3 — Parser

Responsabilité :

```text
Analyse syntaxique
```

Transformation :

```text
Tokens

↓

Instructions logiques
```

Exemple :

```asm
LOAD A, 1000h
```

devient :

```text
Instruction LOAD

Registre A

Adresse 0x1000
```

---

### Étape 4 — Encoder

Responsabilité :

```text
Transformation ISA
```

Transformation :

```text
Instruction logique

↓

Opcode binaire
```

Exemple :

```asm
LOAD A, 1000h
```

devient :

```text
11h

00h

00h

10h
```

---

### Étape 5 — ROM Writer

Responsabilité :

```text
Écriture de la ROM finale
```

Sortie :

```text
programme.rom
```

---

## Architecture Logicielle

### Vue Générale

```text
Assembler

├── Lexer
├── Parser
├── Encoder
└── ROMWriter
```

---

## Composant Lexer

### Objectif du Lexer

Transformer le texte brut en tokens.

---

### Responsabilités du Lexer

```text
Découpage lexical

Suppression des commentaires

Gestion des espaces

Reconnaissance des registres

Reconnaissance des instructions

Reconnaissance des nombres

Reconnaissance de la ponctuation
```

---

### Structure du Lexer

```text
tools/assembler/

└── Lexer/
```

---

### Entrée du Lexer

```asm
ADD A, B
```

---

### Sortie du Lexer

```text
TOKEN_ADD

TOKEN_REGISTER_A

TOKEN_COMMA

TOKEN_REGISTER_B
```

---

## Composant Parser

### Objectif du Parser

Valider la grammaire du langage.

---

### Responsabilités du Parser

```text
Validation syntaxique

Validation des opérandes

Construction des instructions logiques
```

---

### Structure du Parser

```text
tools/assembler/

└── Parser/
```

---

### Entrée du Parser

```text
Tokens
```

---

### Sortie du Parser

```text
Instruction AST
```

---

## Composant Encoder

### Objectif de l'Encoder

Appliquer les règles de l'ISA Azure‑8.

---

### Responsabilités de l'Encoder

```text
Association instruction → opcode

Encodage registres

Encodage adresses

Génération du flux binaire
```

---

### Structure de l'Encoder

```text
tools/assembler/

└── Encoder/
```

---

## Composant ROM Writer

### Objectif du ROM Writer

Créer le fichier ROM final.

---

### Responsabilités du ROM Writer

```text
Création du fichier

Écriture binaire

Validation finale
```

---

### Sortie du ROM Writer

```text
programme.rom
```

---

## Gestion des Erreurs

### Niveau Lexer

Exemples :

```text
Caractère inconnu

Nombre invalide

Token inconnu
```

---

### Niveau Parser

Exemples :

```text
Instruction inconnue

Nombre d'opérandes incorrect

Registre invalide
```

---

### Niveau Encoder

Exemples :

```text
Adresse hors limites

Opcode inexistant

Instruction non supportée
```

---

## Fichiers Prévus

```text
tools/

└── assembler/

    ├── Assembler/
    │
    ├── Lexer/
    │
    ├── Parser/
    │
    └── Encoder/
```

---

## Validation

Chaque composant devra disposer de tests dédiés.

### Tests du Lexer

```text
TestLexerInstructions

TestLexerRegisters

TestLexerNumbers

TestLexerComments
```

---

### Tests du Parser

```text
TestParserMOV

TestParserLOAD

TestParserSTORE

TestParserErrors
```

---

### Tests de l'Encoder

```text
TestEncoderMOV

TestEncoderLOAD

TestEncoderSTORE

TestEncoderCALL

TestEncoderRET
```

---

### Tests du ROM Writer

```text
TestROMWriter

TestROMOutput
```

---

## Évolutions Futures

Version 1.0 :

```text
Labels : Non supportés

Macros : Non supportées

Directives : Non supportées

Inclusions : Non supportées
```

---

Version future :

```text
Labels

Macros

Constantes symboliques

Directives

Assemblage multi-fichiers
```

---

## Objectif de la v0.0.5

À la fin du cycle :

```text
Programme ASM

↓

Analyse lexicale

↓

Analyse syntaxique

↓

Encodage

↓

ROM valide

↓

Exécution Azure‑8
```

doit fonctionner pour l'ensemble de l'ISA v0.0.4.

---

## Conclusion

L'assembleur Azure‑8 constitue le premier outil de développement officiel destiné à la machine virtuelle Azure‑8.

Son architecture repose sur une séparation stricte des responsabilités :

```text
Lexer

Parser

Encoder

ROM Writer
```

afin de garantir la simplicité, la maintenabilité et la stabilité de l'outillage Azure‑8.

---

**Fin du document**
**Azure-8_Assembler_Architecture_v1.0.md**
**Version : 1.0**
**Statut : Draft**
