# Azure-8 Assembler Specification v1.0

**Projet :** Azure-8  
**Document :** Spécification de l'Assembleur  
**Version :** 1.0  
**Statut :** Draft  
**Type :** Outil de Développement  
**Cycle :** v0.0.5

---

## Introduction

Ce document définit la spécification officielle du premier assembleur Azure‑8.

L'objectif est de permettre la transformation de fichiers source textuels en ROMs exécutables par le processeur Azure‑8.

Transformation générale :

```text
programme.a8s

↓

Azure8Assembler

↓

programme.az8
```

## Extensions de fichiers

| Type | Extension |
| -------- | -------- |
| Source assembleur Azure‑8 | .a8s |
| ROM binaire Azure‑8 | .az8 |

Les fichiers `.a8s` sont transformés par l'assembleur Azure‑8 en fichiers binaires `.az8`.

---

## Objectifs

L'assembleur doit permettre :

- l'écriture de programmes Azure‑8 lisibles ;
- la génération automatique de ROMs ;
- la réduction des manipulations binaires manuelles ;
- la préparation du futur SDK Azure‑8 ;
- la préparation du futur IDE Azure‑8.

---

## Philosophie

L'assembleur Azure‑8 repose sur les principes suivants :

```text
Lisibilité

Simplicité

Prévisibilité

Facilité d'apprentissage

Correspondance directe avec l'ISA
```

---

## Structure Générale

Un programme source est constitué d'instructions Azure‑8.

Exemple :

```asm
LOAD A, 1000h
LOAD B, 1001h

ADD A, B

STORE A, 2000h

HLT
```

---

## Format de Fichier

### Extension

```text
.asm
```

---

### Encodage

```text
UTF-8
```

---

### Fin de ligne

Formats acceptés :

```text
LF
CRLF
```

---

## Registres

Registres autorisés :

```text
A
B
C
D
```

---

## Représentation des Valeurs

### Hexadécimal

Format :

```asm
1000h
FFFFh
00h
```

---

### Décimal

Format :

```asm
10
255
1024
```

---

## Instructions Supportées

### Contrôle CPU

```asm
NOP
HLT
```

---

### Manipulation de Données

```asm
MOV destination, source

LOAD registre, adresse

STORE registre, adresse
```

Exemples :

```asm
MOV A, B

LOAD A, 1000h

STORE A, 2000h
```

---

### Gestion de Pile

```asm
PUSH A

POP B

CALL 2000h

RET
```

---

### Arithmétique

```asm
INC A

DEC A

ADD A, B

SUB A, B
```

---

### Comparaison

```asm
CMP A, B
```

---

### Branchements

```asm
JMP 1000h

JZ 1000h

JNZ 1000h
```

---

## Commentaires

### Commentaire de ligne

Syntaxe :

```asm
; commentaire
```

Exemple :

```asm
LOAD A, 1000h ; lecture mémoire
```

---

## Gestion des Espaces

L'assembleur doit ignorer :

```text
Espaces

Tabulations

Lignes vides
```

Exemples valides :

```asm
LOAD A,1000h

LOAD A, 1000h

LOAD    A,     1000h
```

---

## Structure d'Assemblage

### Étape 1 — Lecture

Lecture du fichier source.

---

### Étape 2 — Analyse Lexicale

Responsable :

```text
Lexer
```

---

### Étape 3 — Analyse Syntaxique

Responsable :

```text
Parser
```

---

### Étape 4 — Encodage

Responsable :

```text
Encoder
```

---

### Étape 5 — Génération ROM

Responsable :

```text
Assembler
```

---

## Architecture Logicielle

```text
Assembler

├── Lexer
├── Parser
├── Encoder
└── ROM Writer
```

---

## Gestion des Erreurs

### Instruction inconnue

Source :

```asm
MULT A, B
```

Erreur :

```text
Unknown instruction
```

---

### Registre invalide

Source :

```asm
MOV E, A
```

Erreur :

```text
Invalid register
```

---

### Adresse invalide

Source :

```asm
LOAD A, 100000h
```

Erreur :

```text
Address out of range
```

---

### Paramètres invalides

Source :

```asm
ADD A
```

Erreur :

```text
Invalid operand count
```

---

## ROM Générée

La sortie standard de l'assembleur est :

```text
programme.rom
```

Compatible avec :

```text
Azure‑8

AzureLauncher
```

---

## Validation

Chaque instruction supportée doit disposer :

```text
d'un test assembleur dédié
```

---

### Tests Prévus

```text
TestAssemblerNOP
TestAssemblerHLT

TestAssemblerMOV
TestAssemblerLOAD
TestAssemblerSTORE

TestAssemblerPUSH
TestAssemblerPOP
TestAssemblerCALL
TestAssemblerRET

TestAssemblerINC
TestAssemblerDEC
TestAssemblerADD
TestAssemblerSUB

TestAssemblerCMP

TestAssemblerJMP
TestAssemblerJZ
TestAssemblerJNZ
```

---

## Fonctionnalités Hors Périmètre

Version 1.0 :

```text
Pas de labels

Pas de macros

Pas d'inclusion de fichiers

Pas de constantes nommées

Pas de directives avancées
```

Ces fonctionnalités pourront être étudiées ultérieurement.

---

## Objectif de la v0.0.5

À la fin de la version v0.0.5 :

```text
Un programme ASM

↓

Peut être assemblé

↓

Produit une ROM

↓

Exécutable par Azure‑8
```

---

## Livrables

```text
tools/assembler/

├── Assembler
├── Encoder
├── Lexer
└── Parser
```

---

## Conclusion

L'assembleur Azure‑8 constitue le premier outil de développement officiel de l'écosystème Azure.

Il transforme Azure‑8 d'une machine virtuelle stable en une plateforme réellement programmable.

Cette première version privilégie :

- la simplicité ;
- la lisibilité ;
- la fiabilité ;
- la conformité avec l'ISA existante.

---

## Fin du document

Azure-8_Assembler_Specification_v1.0.md

Version : 1.0

Statut : Draft
