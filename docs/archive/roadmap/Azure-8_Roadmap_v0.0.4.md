# Azure-8 Roadmap v0.0.4

Projet : Azure-8  
Version : v0.0.4  
Statut : Historique
Type : Version de Consolidation  
Version Précédente : v0.0.3
Version suivante : v0.0.5

---

## Vision

La version v0.0.4 constitue un cycle complet de consolidation du cœur Azure‑8.

Contrairement aux versions futures, cette version ne vise aucun ajout fonctionnel.

L'ensemble des efforts est consacré à :

- la réduction de la dette technique ;
- la validation du comportement du CPU ;
- le renforcement de la couverture de tests ;
- la modularisation de l'architecture interne ;
- l'amélioration de la maintenabilité ;
- l'organisation documentaire ;
- la préparation des évolutions futures.

---

## Objectif Principal

Finaliser le cœur Azure‑8 avant tout développement :

- d'un assembleur ;
- d'un SDK ;
- d'un IDE ;
- de ROMs applicatives avancées.

Le cœur doit devenir :

- fiable ;
- testable ;
- maintenable ;
- documenté ;
- extensible.

---

## État du Projet

### Documentation

✅ Réorganisée

✅ Documentation active séparée des archives

✅ Rapports v0.0.3 archivés

✅ Releases v0.0.3 archivées

✅ Documentation de consolidation rédigée

---

## Analyse Technique

✅ Première revue du CPU réalisée

✅ Dette technique identifiée

✅ Plan de modularisation rédigé

✅ Checklist de refactorisation créée

✅ Cartographie des FLAGS produite

✅ Matrice des tests produite

---

## Constats Techniques

### Points Positifs

✅ CPU fonctionnel

✅ ISA complète de la v0.0.3 implémentée

✅ Gestion de pile présente

✅ Gestion des FLAGS présente

✅ Couverture fonctionnelle de base existante

### Points d'Attention

✅ Documentation harmonisée

✅ Aucun point critique ouvert

✅ Validation des FLAGS terminée.

✅ ADD
✅ SUB
✅ INC
✅ DEC
✅ CMP

---

## Principe Directeur

### Stabiliser avant d'étendre

Aucune nouvelle fonctionnalité ne sera développée durant le cycle v0.0.4.

La priorité absolue est :

> Renforcer la confiance dans le cœur existant.

---

## Autorisé

✅ Réorganisation documentaire

✅ Refactorisation

✅ Renforcement des tests

✅ Réduction de dette technique

✅ Modularisation CPU

✅ Amélioration de la maintenabilité

✅ Validation fonctionnelle

✅ Optimisation non fonctionnelle

---

## Interdit

❌ Nouvelle instruction ASM

❌ Extension ISA

❌ SDK Azure‑8

❌ IDE Azure‑8

❌ Assembleur Azure‑8

❌ Système graphique

❌ Entrées utilisateur

❌ Audio

❌ Snake

❌ Pong

❌ ROMs applicatives avancées

---

## Priorité Stratégique

La modularisation du CPU est terminée.

La priorité stratégique du cycle devient :

- validation finale ;
- harmonisation documentaire ;
- clôture de la dette technique restante ;
- préparation de la v0.0.5.

---

## Travaux Planifiés

---

## T1 — Clôture des Audits

## Objectif

Finaliser l'ensemble des remarques issues de la v0.0.3.

### Statut

✅ Réalisé

### Priorité

P1

---

## T2 — Nettoyage Documentaire

## Objectif T2

Harmoniser la documentation existante.

### Statut T2

✅ Réalisé

### Priorité T2

P1

---

## T2.1 — Réorganisation Documentaire

## Objectif T2.1

Séparer les documents actifs des archives.

### Résultat attendu

```text
docs/archive/
```

contient exclusivement :

- releases historiques ;
- rapports historiques ;
- roadmaps historiques.

### Statut T2.1

✅ Réalisé

### Priorité T2.1

P1

---

## T3 — Validation Fonctionnelle des FLAGS

### Objectif T3

Valider explicitement les comportements des FLAGS au travers des instructions CPU.

### Statut T3

✅ Réalisé

### Contexte

Les tests actuels démontrent principalement :

- le fonctionnement des instructions ;
- le fonctionnement de l'API des FLAGS.

Contexte historique :

Les tests ne démontraient pas suffisamment :

- ZERO ;
- NEGATIVE ;
- CARRY ;
- OVERFLOW.

Cette limitation a été traitée durant la v0.0.4.

---

## T3.1 — Validation ADD

Implémenté :

- TestADD_Zero
- TestADD_Carry
- TestADD_Negative
- TestADD_Overflow

### Priorité T3.1

P1

### Statut T3.1

✅ Réalisé

---

## T3.2 — Validation SUB

Implémenté :

- TestSUB_Zero
- TestSUB_Carry
- TestSUB_Negative
- TestSUB_Overflow

### Priorité T3.2

P1

### Statut T3.2

✅ Réalisé

---

## T3.3 — Validation INC

Implémenté :

- TestINC_Zero
- TestINC_Negative
- TestINC_Overflow

### Priorité T3.3

P1

### Statut T3.3

✅ Réalisé

---

## T3.4 — Validation DEC

Implémenté :

- TestDEC_Zero
- TestDEC_Negative
- TestDEC_Overflow

### Priorité T3.4

P1

### Statut T3.4

✅ Réalisé

---

## T3.5 — Vérification CMP

Décision prise :

CMP met à jour :

- ZERO ;
- NEGATIVE ;
- CARRY.

CMP ne met pas à jour :

- OVERFLOW.

Statut :
✅ Réalisé

### Priorité T3.5

P1

### Statut T3.5

✅ Réalisé

---

## T4 — Consolidation du Cœur

### Objectif de consolidation

Réduire la dette technique du moteur.

### Priorité T4

P1

### Statut T4

✅ Réalisé

---

## T4.1 — Refactorisation Contrôlée

### Objectif de la refactorisation

Améliorer la maintenabilité sans modifier le comportement.

### Critère

Aucune modification fonctionnelle.

### Statut de la refactorisation

✅ Réalisé

---

## T4.2 — Modularisation du CPU

### Objectif de la modularisation

Isoler les responsabilités du processeur.

### Structure Cible

```text
src/Azure8/

CPU.cpp
CPU.h

CPU/
├─ CPUFlags.cpp
├─ CPUFlags.h
├─ CPUInstructions.cpp
└─ CPUInstructions.h
```

### Priorité T4.2

P1

### Statut T4.2

✅ Réalisée

---

## T4.3 — Réduction du Switch d'Opcode

### Objectif T4.3

Réduire la complexité du switch principal.

### Architecture Cible

```cpp
ExecuteMOV();
ExecuteLOAD();
ExecuteSTORE();

ExecuteADD();
ExecuteSUB();

ExecutePUSH();
ExecutePOP();

ExecuteCALL();
ExecuteRET();
```

### Priorité T4.3

P1

### Statut T4.3

✅ Réalisé

---

## T5 — Tests de Robustesse

## T5.1 — Stack Overflow

Livrable :

- TestStackOverflow.cpp

### Statut T5.1

✅ Réalisé

---

## T5.2 — Stack Underflow

Livrable :

- TestStackUnderflow.cpp

### Statut T5.2

✅ Réalisé

---

## T5.3 — MAX_CYCLES

Livrable :

- TestMaxCycles.cpp

### Statut T5.3

✅ Réalisé

---

## T5.4 — ROM Surdimensionnée

Livrable :

- TestLargeROM.cpp

### Statut T5.4

✅ Réalisé

---

## T5.5 — Frontières Mémoire

Livrable :

- TestMemoryBoundary.cpp

### Statut T5.5

✅ Réalisé

---

## Livrables

## Rapports

- Core_Consolidation_Report_v0.0.4.md

- Core_Review_Report_v0.0.4.md

- CPU_Modularization_Plan_v0.0.4.md

- CPU_Refactoring_Checklist_v0.0.4.md

- Flag_Coverage_Report_v0.0.4.md

- Technical_Debt_Report_v0.0.4.md

- Test_Matrix_v0.0.4.md

---

## Nouveaux Tests Attendus

- TestStackOverflow.cpp
- TestStackUnderflow.cpp
- TestMaxCycles.cpp
- TestLargeROM.cpp
- TestMemoryBoundary.cpp

---

## Ordre Recommandé d'Exécution

## Phase 1

### Modularisation du CPU

✅ Isolation des FLAGS réalisée
✅ Isolation des instructions réalisée
✅ CPU modularisé
✅ NOP extrait
✅ HLT extrait
✅ Gestion des opcodes inconnus extraite
✅ Switch réduit à un simple mécanisme de dispatch
✅ Réduction du switch terminée

---

## Critères de Sortie

La v0.0.4 sera considérée comme terminée lorsque :

✅ Documentation harmonisée

✅ Documentation réorganisée

✅ CPU consolidé

✅ Mémoire consolidée

✅ Pile consolidée

✅ FLAGS validés

✅ OVERFLOW démontré

✅ CPU modularisé

✅ Instructions isolées

✅ FLAGS isolés

✅ Switch simplifié

✅ Tests de robustesse présents

✅ Aucun point critique ouvert

✅ Aucune régression observée

---

## Décision

État actuel :

☒ Cycle initié

☒ Analyse terminée

☒ Préparation terminée

☒ Réorganisation documentaire terminée

☒ Validation FLAGS terminée

☒ Modularisation CPU terminée

☒ Consolidation validée

☒ Clôture du cycle validée

☒ Release publiée

---

## Préparation de la Suite

La version suivante ne pourra commencer qu'après :

- validation complète des FLAGS ;
- modularisation du CPU ;
- validation des protections critiques ;
- clôture de la dette technique principale.

Historique :

Les conditions de sortie ont été satisfaites.

La version v0.0.5 a été ouverte après validation
de la documentation, des tests et de la consolidation.

Les sujets suivants restent hors périmètre jusqu'à la fin de la v0.0.4 :

- Assembleur Azure‑8
- SDK Azure‑8
- IDE Azure‑8
- ROMs applicatives avancées
- Snake
- Pong

---

**Fin du document**  
**Azure-8_Roadmap_v0.0.4.md**  
**Version : v0.0.4**  
**Statut : Historique**
