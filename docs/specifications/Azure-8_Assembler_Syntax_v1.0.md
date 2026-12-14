<!-- markdownlint-disable MD025 -->

# Azure-8 Assembler Syntax Specification v1.0

Projet : Azure-8

Écosystème : AzureEngine

Document : Spécification de la Syntaxe Assembleur

Version : 1.0

Statut : Draft

Cycle : v0.0.5

Type : Spécification du Langage

---

# Introduction

Ce document définit la syntaxe officielle du langage assembleur Azure‑8.

Il constitue la référence de développement pour :

- l'assembleur Azure‑8 ;
- les outils de validation ;
- le futur SDK Azure‑8 ;
- le futur IDE Azure‑8 ;
- les ROMs de démonstration ;
- les programmes utilisateurs.

Toute implémentation de l'assembleur devra respecter cette spécification.

---

# Objectifs

Le langage assembleur Azure‑8 doit être :

- simple à apprendre ;
- lisible ;
- cohérent avec l'ISA Azure‑8 ;
- facilement analysable ;
- facilement compilable ;
- stable dans le temps.

---

# Philosophie

Le langage Azure‑8 privilégie :

```text
Simplicité

Lisibilité

Prévisibilité

Facilité d'apprentissage

Correspondance directe avec le CPU
```

Le langage évite volontairement les constructions complexes.

---

# Format des Fichiers

## Extension

```text
.asm
```

---

## Encodage

```text
UTF-8
```

---

## Fin de Ligne

Formats acceptés :

```text
LF
CRLF
```

---

# Sensibilité à la Casse

Le langage n'est pas sensible à la casse.

Les exemples suivants sont équivalents :

```asm
MOV A, B
mov a, b
Mov A, B
```

L'assembleur normalise automatiquement les mots-clés.

---

# Commentaires

## Commentaire Simple

Syntaxe :

```asm
; commentaire
```

Exemple :

```asm
; Premier programme Azure-8
```

---

## Commentaire Fin de Ligne

```asm
LOAD A, 1000h ; lecture mémoire
```

---

# Gestion des Espaces

L'assembleur ignore :

- espaces ;
- tabulations ;
- lignes vides.

Les exemples suivants sont valides :

```asm
LOAD A,1000h
```

```asm
LOAD A, 1000h
```

```asm
LOAD     A,     1000h
```

---

# Registres

Registres autorisés :

```text
A
B
C
D
```

---

# Valeurs Numériques

## Hexadécimal

Format officiel :

```asm
00h
FFh
1000h
FFFFh
```

---

## Décimal

Format autorisé :

```asm
0
42
255
1024
65535
```

---

# Adresses Mémoire

Toutes les adresses mémoire sont sur 16 bits.

Exemples :

```asm
0000h
1000h
8000h
FFFFh
```

---

# Syntaxe des Instructions

## Contrôle CPU

### NOP

Syntaxe :

```asm
NOP
```

Exemple :

```asm
NOP
```

---

### HLT

Syntaxe :

```asm
HLT
```

Exemple :

```asm
HLT
```

---

## Manipulation de Données

### MOV

Syntaxe :

```asm
MOV destination, source
```

Exemple :

```asm
MOV A, B
```

---

### LOAD

Syntaxe :

```asm
LOAD registre, adresse
```

Exemple :

```asm
LOAD A, 1000h
```

---

### STORE

Syntaxe :

```asm
STORE registre, adresse
```

Exemple :

```asm
STORE A, 2000h
```

---

# Gestion de Pile

## PUSH

Syntaxe :

```asm
PUSH registre
```

Exemple :

```asm
PUSH A
```

---

## POP

Syntaxe :

```asm
POP registre
```

Exemple :

```asm
POP A
```

---

## CALL

Syntaxe :

```asm
CALL adresse
```

Exemple :

```asm
CALL 2000h
```

---

## RET

Syntaxe :

```asm
RET
```

Exemple :

```asm
RET
```

---

# Arithmétique

## INC

Syntaxe :

```asm
INC registre
```

Exemple :

```asm
INC A
```

---

## DEC

Syntaxe :

```asm
DEC registre
```

Exemple :

```asm
DEC A
```

---

## ADD

Syntaxe :

```asm
ADD destination, source
```

Exemple :

```asm
ADD A, B
```

---

## SUB

Syntaxe :

```asm
SUB destination, source
```

Exemple :

```asm
SUB A, B
```

---

# Comparaison

## CMP

Syntaxe :

```asm
CMP registre1, registre2
```

Exemple :

```asm
CMP A, B
```

---

# Branchements

## JMP

Syntaxe :

```asm
JMP adresse
```

Exemple :

```asm
JMP 4000h
```

---

## JZ

Syntaxe :

```asm
JZ adresse
```

Exemple :

```asm
JZ 4000h
```

---

## JNZ

Syntaxe :

```asm
JNZ adresse
```

Exemple :

```asm
JNZ 4000h
```

---

# Programme Minimal

```asm
; Premier programme Azure-8

LOAD A, 1000h
LOAD B, 1001h

ADD A, B

STORE A, 2000h

HLT
```

---

# Labels

## Statut des labels

Version 1.0 :

```text
Non implémenté
```

Les labels ne font pas partie du périmètre initial.

---

# Macros

## Statut des macros

Version 1.0 :

```text
Non implémenté
```

---

# Directives

## Statut des directives

Version 1.0 :

```text
Non implémenté
```

---

# Inclusion de Fichiers

## Statut de l'inclusion

Version 1.0 :

```text
Non implémenté
```

---

# Gestion des Erreurs

L'assembleur doit détecter :

## Instruction inconnue

```asm
MULT A, B
```

Erreur :

```text
Unknown instruction
```

---

## Registre invalide

```asm
MOV E, A
```

Erreur :

```text
Invalid register
```

---

## Adresse invalide

```asm
LOAD A, 100000h
```

Erreur :

```text
Address out of range
```

---

## Nombre d'opérandes incorrect

```asm
ADD A
```

Erreur :

```text
Invalid operand count
```

---

# Objectif de la v0.0.5

À la fin du cycle v0.0.5 :

```text
Programme ASM

↓

Lexer

↓

Parser

↓

Encoder

↓

ROM

↓

Azure‑8
```

doit fonctionner pour l'intégralité de l'ISA v0.0.4.

---

# Décisions de la Version 1.0

☒ Commentaire : ;

☒ Registres : A B C D

☒ Hexadécimal : 1000h

☒ Langage insensible à la casse

☒ Labels non implémentés

☒ Macros non implémentées

☒ Directives non implémentées

☒ Inclusion de fichiers non implémentée

---

# Contraintes de la Version 1.0

La version 1.0 de l'assembleur ne supporte pas :

- les labels ;
- les macros ;
- les directives ;
- l'inclusion de fichiers ;
- les expressions arithmétiques ;
- les constantes symboliques.

Ces fonctionnalités pourront être étudiées ultérieurement.

---

# Conclusion

Cette spécification définit la syntaxe officielle du langage assembleur Azure‑8.

Elle constitue la base du développement :

- de l'assembleur Azure‑8 ;
- du futur SDK ;
- du futur IDE ;
- des outils de validation ;
- des futures ROMs de démonstration.

La priorité de cette première version est la stabilité du langage avant toute extension future.

---

**Fin du document**
**Azure-8_Assembler_Syntax_v1.0.md**
**Version : 1.0**
**Statut : Draft**
