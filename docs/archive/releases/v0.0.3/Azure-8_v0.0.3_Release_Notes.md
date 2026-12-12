# Azure-8 v0.0.3 Release Notes

> Projet : **Azure-8**
>
> Écosystème : **AzureEngine**
>
> Version : **v0.0.3**
>
> Type : **Première Release Officielle**
>
> Statut : **Historique**
>
> Version suivante : **v0.0.4**
>
> Tag Git :
>
> ```txt
> azure8-v0.0.3
> ```

---

## Introduction

La version v0.0.3 représente la première release officielle de la machine virtuelle Azure‑8.

Cette version clôt la phase fondatrice du projet et marque une étape importante dans l'évolution de l'écosystème AzureEngine.

Azure‑8 n'est plus considéré comme le projet principal.

Azure‑8 devient désormais :

- Le premier module officiel AzureEngine.

Cette release sert de référence technique pour :

- Azure8-SDK
- Azure8-IDE
- AzureLauncher
- CHIP-8
- Les futurs modules Azure

---

## Résumé de la Release

### Objectifs Atteints

```txt
✅ CPU complet

✅ Mémoire complète

✅ Pile complète

✅ Jeu d'instructions v0.0.3

✅ ROMs de validation

✅ Tests automatisés

✅ Documentation complète

✅ Structure modulaire AzureEngine
```

---

## État Général

| Domaine | État |
| ---------- | ---------- |
| Fonctionnalités | ✅ Terminées |
| Tests | ✅ Terminés |
| ROMs | ✅ Terminées |
| Documentation | ✅ Terminée |
| Release | ✅ Publiée |

---

## Fonctionnalités Principales

### CPU Azure‑8

### Architecture

- CPU 8 bits
- Adressage mémoire 16 bits
- Little Endian

---

## Registres

### Registres Utilisateur

- A
- B
- C
- D

---

### Registres Système

- PC
- SP
- FLAGS

---

## Mémoire

### Capacités

- 64 Ko RAM
- Read8()
- Write8()
- Read16()
- Write16()

---

## Pile

### Opérations

- Push8()
- Pop8()
- Push16()
- Pop16()

---

## FLAGS

- ZERO
- CARRY
- NEGATIVE
- OVERFLOW

---

## Jeu d'Instructions

### Contrôle CPU

- NOP
- HLT

---

## Manipulation des Données

- MOV
- LOAD
- STORE

---

## Instructions de Pile

- PUSH
- POP
- CALL
- RET

---

## Arithmétique

- INC
- DEC
- ADD
- SUB

---

## Comparaison

- CMP

---

## Branchements

- JMP
- JZ
- JNZ

---

## Validation Fonctionnelle

### ROMs Fondamentales

- nop.rom
- halt.rom
- invalid.rom

---

## ROMs Instructions

- mov.rom
- load.rom
- store.rom
- push.rom
- pop.rom
- call.rom
- ret.rom
- inc.rom
- dec.rom
- add.rom
- sub.rom
- cmp.rom
- jmp.rom
- jz.rom
- jnz.rom

---

## ROMs Infrastructure

- memory16.rom
- stack8.rom
- stack16.rom

---

## Résultat

- 21 ROMs de validation disponibles.

---

## Tests

### Tests Infrastructure

- TestCPU
- TestMemory
- TestStack
- TestFlags

---

### Tests Instructions

- TestInstructionMOV.cpp
- TestInstructionLOAD.cpp
- TestInstructionSTORE.cpp
- TestInstructionPUSH.cpp
- TestInstructionPOP.cpp
- TestInstructionCALL.cpp
- TestInstructionRET.cpp
- TestInstructionINC.cpp
- TestInstructionDEC.cpp
- TestInstructionADD.cpp
- TestInstructionSUB.cpp
- TestInstructionCMP.cpp
- TestInstructionJMP.cpp
- TestInstructionJZ.cpp
- TestInstructionJNZ.cpp

---

### Couverture

Cette version couvre :

- CPU
- Mémoire
- Pile
- FLAGS
- Instructions

---

## Architecture du Dépôt

La v0.0.3 introduit la structure définitive du module Azure‑8.

```txt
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
```

---

## Intégration AzureEngine

Azure‑8 devient officiellement :

- Premier module AzureEngine

Manifest : azure8.module.json

Type : machine

Identifiant : azure8

---

## Documentation Livrée

### Documentation Technique

- Azure-8_CPU_Architecture_v1.0.md
- Azure-8_Technical_Specification_v0.0.3.md
- Azure-8_Instruction_Set_v0.0.3.md

---

### Documentation Développeur

- Azure-8_Architecture_Guide.md
- Azure-8_Development_Roadmap_v1.0.md

---

### Roadmaps

- Azure-8_Roadmap_v0.0.1.md
- Azure-8_Roadmap_v0.0.2.md
- Azure-8_Roadmap_v0.0.3.md

---

### Documentation de Release

- Release Checklist
- Release Report
- Release Notes

---

## Audits Associés

Avant publication définitive :

- Security Audit
- Quality Audit
- Documentation Audit

doivent être validés.

---

## Changements Majeurs

### Architecture Technique

```txt
Stabilisation complète du CPU
```

---

### Documentation

```txt
Refonte complète de la documentation
```

---

### Dépôt

```txt
Réorganisation complète du projet
en module autonome AzureEngine
```

---

### AzureEngine

```txt
Azure‑8 devient le premier module officiel.
```

---

## Limitations Connues

Les éléments suivants ne font pas partie de la v0.0.3 :

- Azure8-SDK
- Azure8-IDE
- AzureLauncher
- Marketplace
- CHIP‑8

Ils seront développés dans les versions futures de l'écosystème.

Historique :

Les orientations initialement envisagées
après la v0.0.3 ont été réévaluées.

La v0.0.4 est finalement devenue un cycle
de consolidation du cœur Azure‑8.

---

## Étapes Suivantes

Après la publication du tag :

azure8-v0.0.3

Le développement devait initialement suivre :

Azure8-SDK v0.0.1
↓
Azure8-IDE v0.0.1
↓
AzureEngine Launcher
↓
CHIP‑8

Historique :

La v0.0.4 a finalement été réorientée vers un cycle de consolidation complète du cœur Azure‑8.

---

## Conclusion

La release Azure‑8 v0.0.3 marque :

✅ L'aboutissement du premier cycle de développement

✅ La stabilisation de l'architecture Azure‑8

✅ La validation du modèle AzureEngine

✅ La création du premier module officiel de l'écosystème

Cette version constitue la base de référence technique sur laquelle reposera la suite du développement AzureEngine.

Note historique :

Ce document a été rédigé avant la formalisation
de la séparation AzureEngine / AzureLauncher.

---

### Azure‑8 v0.0.3

- Première Release Officielle
- Premier Module AzureEngine
- **Tag : azure8-v0.0.3**
