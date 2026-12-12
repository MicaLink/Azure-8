# CPU Modularization Report v0.0.4

Projet : Azure-8  
Version : v0.0.4  
Type : Rapport de Modularisation du CPU
Statut : Historique
Version suivante : v0.0.5
Cycle : Consolidation du Cœur

---

## Objectif

Le présent document définit la stratégie de modularisation du composant CPU dans le cadre du cycle de consolidation v0.0.4.

L'objectif n'est pas d'ajouter de nouvelles fonctionnalités.

L'objectif est de :

- améliorer la lisibilité ;
- améliorer la maintenabilité ;
- préparer les futures évolutions ;
- réduire la taille de CPU.cpp ;
- mieux séparer les responsabilités ;
- faciliter les futurs travaux sur l'assembleur, le SDK et l'IDE.

---

## Principe Directeur

### Stabiliser avant d'étendre

La modularisation doit respecter une règle absolue :

> Aucune modification fonctionnelle n'est autorisée.

Le comportement du CPU doit rester strictement identique avant et après la modularisation.

Les opérations réalisées devront être uniquement :

- structurelles ;
- organisationnelles ;
- architecturales.

---

## État Initial

### Structure

```text
src/Azure8/

CPU.cpp
CPU.h

Memory.cpp
Memory.h

Emulator.cpp
Emulator.h
```

---

## Constats

### Positifs

✅ Structure simple

✅ Facile à comprendre

✅ Peu de fichiers

---

### Limites

⚠ CPU.cpp centralise plusieurs responsabilités.

⚠ Gestion des FLAGS mélangée à l'exécution des instructions.

⚠ Logique des instructions regroupée dans un seul fichier.

⚠ Le switch d'opcodes risque de croître continuellement.

⚠ La maintenance deviendra plus difficile avec l'évolution du projet.

---

## Structure Cible

### Organisation Générale

```text
src/
├─ Azure8/
│
├─ CPU.cpp
├─ CPU.h
│
├─ Memory.cpp
├─ Memory.h
│
├─ Emulator.cpp
├─ Emulator.h
│
└─ CPU/
   ├─ CPUFlags.cpp
   ├─ CPUFlags.h
   ├─ CPUInstructions.cpp
   └─ CPUInstructions.h

src/Core/
└─ Type.h
```

---

## Architecture Cible

### CPU.cpp

### Rôle

Le composant CPU principal reste le point d'entrée public du processeur.

### Responsabilités du CPU

- cycle CPU ;
- orchestration ;
- coordination ;
- appel des composants spécialisés.

### Responsabilités Exclues

- calcul détaillé des FLAGS ;
- implémentation complète des instructions.

---

## CPUFlags

### Fichiers

```text
CPUFlags.cpp
CPUFlags.h
```

### Responsabilités

- flag ZERO ;
- flag NEGATIVE ;
- flag CARRY ;
- flag OVERFLOW ;
- helpers associés.

### Avantages

- logique des FLAGS centralisée ;
- meilleure testabilité ;
- meilleure lisibilité.

---

## CPUInstructions

### Fichiers d'instructions

```text
CPUInstructions.cpp
CPUInstructions.h
```

### Responsabilités des instructions

- MOV ;
- LOAD ;
- STORE ;
- PUSH ;
- POP ;
- CALL ;
- RET ;
- INC ;
- DEC ;
- ADD ;
- SUB ;
- CMP ;
- JMP ;
- JZ ;
- JNZ ;
- NOP ;
- HLT.

### Avantages des instructions

- ISA regroupée ;
- maintenance simplifiée ;
- préparation des évolutions futures.

---

## Réduction du Switch d'Opcode

### État Actuel

Architecture supposée :

```cpp
switch(opcode)
{
    ...
}
```

Cette architecture est acceptable pour un nombre réduit d'instructions.

---

## Objectif v0.0.4

Conserver le switch tout en extrayant progressivement la logique métier.

---

## Architecture Intermédiaire

```cpp
switch(opcode)
{
    case MOV:
        ExecuteMOV();
        break;

    case LOAD:
        ExecuteLOAD();
        break;

    case STORE:
        ExecuteSTORE();
        break;
}
```

Le switch reste présent mais ne contient plus l'implémentation détaillée.

---

## Architecture Future

Hors périmètre v0.0.4.

Possibilités :

```cpp
InstructionDispatcher
```

ou

```cpp
InstructionTable
```

Ces évolutions seront étudiées dans des versions ultérieures.

---

## Plan de Migration

### Phase 1 — Analyse

Objectif :

Documenter l'existant.

#### Travaux — Analyse

- inventaire des responsabilités ;
- inventaire des dépendances ;
- cartographie CPU → FLAGS ;
- cartographie CPU → Instructions.

#### Critères — Analyse

- ☒ Inventaire terminé
- ☒ Dépendances identifiées

---

## Phase 2 — Création de la Structure

Objectif :

Préparer l'arborescence cible.

### Travaux — Structure

Création du dossier :

```text
src/Azure8/CPU/
```

Création des fichiers :

```text
CPUFlags.cpp
CPUFlags.h

CPUInstructions.cpp
CPUInstructions.h
```

#### Critères — Structure

- ☒ Structure créée
- ☒ Compilation maintenue

---

## Phase 3 — Extraction des FLAGS

Objectif :

Isoler complètement la logique des FLAGS.

### Travaux — FLAGS

Migration :

- ZERO ;
- NEGATIVE ;
- CARRY ;
- OVERFLOW.

### Critères — FLAGS

- ☒ CPU compile
- ☒ Comportement identique
- ☒ Tests existants valides

---

## Phase 4 — Extraction des Instructions

Objectif :

Déplacer progressivement l'ISA.

### Travaux — Instructions

Migration :

- MOV ;
- LOAD ;
- STORE ;
- PUSH ;
- POP ;
- CALL ;
- RET ;
- INC ;
- DEC ;
- ADD ;
- SUB ;
- CMP ;
- JMP ;
- JZ ;
- JNZ ;
- NOP ;
- HLT.

### Critères — Instructions

- ☒ Compilation réussie
- ☒ ISA inchangée
- ☒ Tests valides

---

## Phase 5 — Allègement du Switch

Objectif :

Réduire la complexité du switch principal.

### Travaux — Switch

Remplacement progressif des blocs logiques par :

```cpp
ExecuteMOV();
ExecuteLOAD();
ExecuteSTORE();
```

#### Critères — Switch

- ☒ Switch simplifié
- ☒ Lisibilité améliorée
- ☒ Comportement inchangé

---

## Phase 6 — Validation Finale

Objectif :

Valider la modularisation complète.

### Vérifications — Validation finale

- ☒ Build Debug
- ☒ Build Release
- ☒ Harnais de tests
- ☒ Documentation cohérente
- ☒ Aucun comportement modifié

---

## Risques

### R1 — Régression Fonctionnelle

Impact :

Élevé

#### Mesure — Régression fonctionnelle

- aucune modification fonctionnelle ;
- validation continue des tests.

---

### R2 — Dépendances Cachées

Impact :

Moyen

#### Mesure — Dépendances cachées

- cartographie préalable ;
- migration progressive.

---

### R3 — Fragmentation Excessive

Impact :

Moyen

#### Mesure — Fragmentation excessive

- limiter le découpage aux responsabilités clairement identifiées.

---

## Critères de Validation

La modularisation sera considérée comme terminée lorsque :

✅ Architecture CPU

✅ CPUFlags isolé

✅ CPUInstructions isolé

✅ Switch allégé

✅ Compatibilité préservée

✅ Tests validés

✅ Documentation clôturée

---

## Checklist de Clôture

### Structure de clôture

- ☒ Dossier CPU créé
- ☒ CPUFlags créé
- ☒ CPUInstructions créé

---

## Migration

- ☒ FLAGS migrés
- ☒ Instructions migrées
- ☒ Switch allégé

---

## Validation

- ☒ Build Debug valide
- ☒ Build Release valide
- ☒ Tests valides
- ☒ Documentation mise à jour

---

## Décision

Résultat :

✅ Plan rédigé

✅ Analyse terminée

✅ Migration terminée

✅ Modularisation validée

✅ Clôture validée

Note historique :

Ce rapport a été rédigé avant la formalisation
de la séparation AzureEngine / AzureLauncher.

---

**Fin du document**  
**CPU_Modularization_Report_v0.0.4.md**  
**Version : v0.0.4**  
**Statut : Historique**
