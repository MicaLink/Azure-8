# Azure-8 Roadmap v0.0.5

Projet : Azure-8

Version : v0.0.5

Statut : En cours

Type : Outillage et Harmonisation

Version Précédente : v0.0.4 Stable

---

## Vision

La version v0.0.5 marque la transition entre la consolidation du cœur Azure‑8 et la construction de l'écosystème de développement Azure.

Contrairement à la v0.0.4, cette version introduit les premiers outils destinés aux développeurs.

Le cœur Azure‑8 étant désormais considéré comme stable, les efforts se concentrent sur :

- l'exploitation complète de l'ISA existante ;
- l'harmonisation documentaire historique ;
- la création d'un assembleur Azure‑8 ;
- la création de ROMs de démonstration ;
- la préparation du futur SDK Azure‑8 ;
- la préparation du futur IDE Azure‑8.

---

## Objectif Principal

Permettre la création de programmes Azure‑8 sans manipulation manuelle des ROMs.

La priorité devient :

```text
Programmation
```

et non plus :

```text
Consolidation
```

---

## État Initial

La version v0.0.4 a validé :

✅ CPU

✅ Mémoire

✅ Pile

✅ Jeu d'instructions

✅ FLAGS

✅ Documentation

✅ Architecture

✅ Tests

✅ Robustesse

✅ Audit documentaire

---

## Principe Directeur

### Exploiter avant d'étendre

Avant toute évolution du processeur :

- aucune nouvelle instruction ;
- aucun nouveau registre ;
- aucun nouveau flag ;

l'architecture actuelle doit être pleinement exploitée.

---

## Autorisé

✅ Harmonisation documentaire

✅ Développement d'outils

✅ Création d'un assembleur

✅ Documentation développeur

✅ ROMs de démonstration

✅ Renforcement de l'écosystème Azure

---

## Interdit

❌ Extension ISA

❌ Nouveaux FLAGS

❌ Nouveaux registres

❌ DMA

❌ MMU

❌ Interruptions

❌ Audio

❌ Système graphique

❌ Nouveaux périphériques

❌ Refonte du CPU

---

## Priorité Stratégique

La priorité du cycle v0.0.5 devient :

```text
Créer l'outillage officiel Azure‑8
```

---

## T1 — Harmonisation Documentaire Historique

### Objectif

Uniformiser les documents historiques du projet.

---

## T1.1 — Harmonisation v0.0.1

### Travaux

harmonisation de présentation ;

harmonisation des métadonnées ;

mise à jour des références ;

harmonisation de la roadmap v0.0.1 ;

harmonisation de la spécification technique v0.0.1 ;

ajout du contexte historique AzureEngine / AzureLauncher.

### Priorité

P1

### Statut

✅ Réalisée

---

## T1.2 — Harmonisation v0.0.2

### Objectif de l'harmonisation v0.0.2

Uniformiser les documents de la version v0.0.2.

### Travaux de l'harmonisation v0.0.2

harmonisation de présentation ;

harmonisation des métadonnées ;

mise à jour des références ;

harmonisation de la roadmap v0.0.2 ;

harmonisation de la spécification technique v0.0.2 ;

ajout du contexte historique AzureEngine / AzureLauncher.

### Priorité de l'harmonisation v0.0.2

P1

### Statut de l'harmonisation v0.0.2

✅ Réalisée

---

## Clôture Officielle — T1.3 Harmonisation v0.0.3

### Résultat

L'ensemble des documents historiques de la version v0.0.3 a été harmonisé avec les standards documentaires introduits lors du cycle de consolidation v0.0.4.

Les travaux ont porté sur :

- la roadmap v0.0.3 ;
- les critères de release ;
- la checklist de release ;
- les notes de release ;
- le rapport de release ;
- le rapport de cohérence architecturale ;
- l'audit documentaire ;
- l'audit qualité ;
- l'audit sécurité.

### Validations réalisées

✅ Harmonisation des métadonnées

✅ Harmonisation des statuts

✅ Harmonisation des références documentaires

✅ Harmonisation de la terminologie

✅ Ajout du contexte historique AzureEngine / AzureLauncher

✅ Vérification de la cohérence documentaire

✅ Vérification de la cohérence technique

✅ Vérification de l'archivage

### Documents validés

```text
Azure-8_Roadmap_v0.0.3.md

Release_Criteria_v0.0.3.md

Azure-8_v0.0.3_Release_Checklist.md

Azure-8_v0.0.3_Release_Notes.md

Release_Report_v0.0.3.md

Architecture_Consistency_Report_v0.0.3.md

Documentation_Audit_v0.0.3.md

Quality_Audit_v0.0.3.md

Security_Audit_v0.0.3.md
```

### Résultat obtenu

```text
Documentation harmonisée

Historique préservé

Références cohérentes

Archivage validé

Aucun point critique ouvert
```

### Décision

✅ T1.3 — Harmonisation v0.0.3 terminée

La documentation historique de la version v0.0.3 est désormais considérée comme harmonisée, validée et archivable.

### État

✅ Réalisée

---

## T1.4 — Certification des Archives v0.0.4

### Objectif de la certification

Valider définitivement les documents produits durant le cycle de consolidation v0.0.4 avant leur archivage de référence.

Cette étape garantit :

- la cohérence documentaire ;
- la cohérence des statuts ;
- la cohérence des références croisées ;
- la cohérence avec l'architecture Azure ;
- la cohérence avec la séparation AzureEngine / AzureLauncher ;
- l'absence de point critique ouvert.

### Travaux de certification

✅ Certification de la roadmap v0.0.4

✅ Certification du plan de validation des FLAGS

✅ Certification du rapport de consolidation du cœur

✅ Certification du rapport de revue du cœur

✅ Certification du rapport de modularisation CPU

✅ Certification de la checklist de refactorisation CPU

✅ Certification de la checklist d'audit documentaire

✅ Certification du rapport de couverture des FLAGS

✅ Certification du rapport de dette technique

✅ Certification de la matrice de couverture des tests

### Documents certifiés

```text
Azure-8_Roadmap_v0.0.4.md

Arithmetic_Flag_Validation_Plan_v0.0.4.md

Core_Consolidation_Report_v0.0.4.md

Core_Review_Report_v0.0.4.md

CPU_Modularization_Report_v0.0.4.md

CPU_Refactoring_Checklist_v0.0.4.md

Documentation_Audit_Checklist_v0.0.4.md

Flag_Coverage_Report_v0.0.4.md

Technical_Debt_Report_v0.0.4.md

Test_Matrix_v0.0.4.md
```

### Résultats de la certification

```text
Documentation harmonisée

Archives cohérentes

Références cohérentes

Dette documentaire résorbée

Aucun point critique ouvert

Archivage validé
```

### Décision de certification

✅ Archives v0.0.4 certifiées

✅ Cycle v0.0.4 définitivement clôturé

✅ Transition vers la phase d'outillage validée

### Priorité de la certification

P1

### Statut de la certification

✅ Réalisée

---

## T2 — Assembleur Azure‑8

### Objectif du T2

Créer le premier assembleur officiel Azure‑8.

### Priorité du T2

P1

### Statut du T2

🔄 En cours : chaîne nominale réalisée et testée, consolidation restante

---

## Fonction

```text
programme.a8s

↓

AzureASM (Lexer → Parser → Encoder)

↓

programme.az8
```

---

## Instructions Supportées

```text
NOP
HLT

MOV
LOAD
STORE

PUSH
POP
CALL
RET

INC
DEC
ADD
SUB

CMP

JMP
JZ
JNZ
```

---

## Livrables

```text
tools/

└── assembler/
```

---

## Avancement détaillé du T2

### T2.1 à T2.6 — Composants réalisés

- ✅ **T2.1 Lexer :** instructions, registres, nombres décimaux et hexadécimaux, virgules et commentaires ; traitement des commentaires ligne par ligne corrigé et testé.
- ✅ **T2.2 Parser :** familles d'instructions de l'ISA existante prises en charge sur les scénarios nominaux testés.
- ✅ **T2.3 Encoder :** opcodes et encodage little-endian testés.
- ✅ **T2.4 Façade Assembler :** chaîne Lexer → Parser → Encoder testée.
- ✅ **T2.5 Lecture `.a8s` :** test d'intégration réussi.
- ✅ **T2.6 Écriture `.az8` et CLI `azureasm.exe` :** tests de fichier et essai manuel réussis.

Ces validations portent sur les scénarios déjà exécutés ; elles ne certifient pas toutes les entrées invalides.

### T2.7 — Consolidation fonctionnelle d'AzureASM

**Priorité :** P1  
**Statut :** 🔄 En cours

- ✅ **T2.7.1 :** correction des commentaires au fil des lignes et test multiligne validé.
- ⬜ **T2.7.2 :** validation stricte du Parser : opérandes manquants, séparateurs incorrects, registres et adresses non valides.
- ⬜ **T2.7.3 :** vérification des bornes numériques, tailles d'opérandes et accès de l'Encoder.
- ⬜ **T2.7.4 :** erreurs d'entrée/sortie, fichiers vides ou trop grands, chemins et diagnostics du CLI.
- ⬜ **T2.7.5 :** tests négatifs et validation complète de non-régression.

### T2.8 — Audit global des tests, erreurs et sécurité

**Priorité :** P1  
**Statut :** ⬜ À réaliser

- **T2.8.1 :** inventorier l'intégralité de `tests/`, les fonctions exécutées et la tâche `Build Tests`.
- **T2.8.2 :** établir une matrice des cas normaux, limites, erreurs et protections déjà couverts ou manquants pour CPU, mémoire, pile, FLAGS, instructions, émulateur, Lexer, Parser, Encoder, façade et CLI.
- **T2.8.3 :** rechercher accès hors limites, conversions tronquées, erreurs silencieuses, allocations excessives et anomalies d'état ; distinguer risque suspecté et faille démontrée.
- **T2.8.4 :** ajouter des tests ciblés, corriger les problèmes confirmés et conserver les preuves d'exécution.
- **T2.8.5 :** produire un audit documentant mesures, anomalies, correctifs, risques résiduels et points non résolus.

### T2.9 — Refactorisation globale d'Azure-8

**Priorité :** P1  
**Statut :** ⬜ À réaliser

- **T2.9.1 :** harmoniser le style C++, les commentaires en français, les noms et l'organisation des fichiers.
- **T2.9.2 :** **refactoriser tout le framework de tests**, jamais refactorisé globalement : `tests/main.cpp`, CPU, mémoire, pile, FLAGS, protections, instructions, exécution et assembleur ; examiner assertions, diagnostics, indépendance et nettoyage des fichiers temporaires.
- **T2.9.3 :** revoir l'organisation interne du cœur Azure-8, sans refondre son architecture ni étendre l'ISA.
- **T2.9.4 :** factoriser Lexer, Parser, Encoder, façade et CLI sans changement fonctionnel involontaire.
- **T2.9.5 :** comparer avant/après les résultats des tests et les ROM `.az8`.

### T2.10 — Mesures et optimisation

**Priorité :** P2  
**Statut :** ⬜ À réaliser

- **T2.10.1 :** établir des mesures reproductibles de temps, mémoire, débit de cycles, taille des exécutables et temps d'assemblage.
- **T2.10.2 :** optimiser les points coûteux mesurés du CPU et de l'émulateur, sans modifier le comportement de l'ISA.
- **T2.10.3 :** examiner mémoire, pile, allocations et copies.
- **T2.10.4 :** examiner les allocations et parcours du Lexer, Parser, Encoder, façade et CLI.
- **T2.10.5 :** réduire les coûts évitables des tests sans dégrader leur fiabilité.
- **T2.10.6 :** comparer les performances avant/après et conserver uniquement les améliorations mesurées, sans régression.

---

## T3 — ROMs de Démonstration

### Objectif du lot T3

Créer des exemples complets d'utilisation d'Azure‑8.

### Priorité du T3

P2

### Statut du lot T3

⬜ À réaliser

---

## ROMs Prévues

### Counter

Compteur simple.

---

### LoopDemo

Boucles et branchements.

---

### MemoryDemo

Lecture et écriture mémoire.

---

### StackDemo

Pile et sous-routines.

---

### CallDemo

CALL / RET.

---

## T4 — Documentation Développeur

### Objectif de la phase

Documenter l'utilisation d'Azure‑8.

### Priorité de la documentation développeur

P2

### Statut de la documentation développeur

🔄 En cours : guide utilisateur AzureASM rédigé ; autres guides à produire et vérifier

---

## Documents Cibles

```text
Azure-8_Assembler_User_Guide_v1.0.md (rédigé)

Azure-8_Programming_Guide_v1.0.md

Azure-8_ROM_Format_v1.0.md
```

---

### T4.1 — Audit et harmonisation de toute la documentation

**Priorité :** P1  
**Statut :** ⬜ À réaliser

- Inventorier les documents actifs et les archives : architecture, spécifications, guides, rapports, roadmaps et releases.
- Examiner **un document à la fois** : version, statut, objectifs, chemins, liens, références croisées, terminologie, encodage et cohérence de format Markdown.
- Comparer les affirmations techniques à la spécification ISA, aux sources et aux **résultats de tests réellement disponibles**.
- Rechercher les éléments obsolètes, les points marqués non résolus, les formats `.rom` ou `.asm` encore cités pour les nouveaux outils et les mentions incompatibles avec `.a8s` / `.az8`.
- Conserver explicitement le contexte historique des versions archivées : ne pas transformer rétroactivement des faits historiques en fonctionnalités qui n'existaient pas alors.
- Ajuster les guides et rapports au bon niveau de validation : *implémenté*, *testé*, *à confirmer*, *prévu*.
- Consigner chaque revue et n'archiver qu'après décision documentée ; les archives v0.0.4 déjà certifiées restent certifiées selon T1.4, toute nouvelle divergence devant faire l'objet d'une note de correction plutôt qu'une annulation implicite.

### T4.2 — Guides restant à finaliser

**Priorité :** P2  
**Statut :** ⬜ À réaliser

- Finaliser les guides de programmation et de format ROM prévus dans le document original.
- Mettre à jour le guide utilisateur AzureASM selon les anomalies et corrections réellement validées.

---

## T5 — Validation de l'Assembleur

### Objectif de la validation

Garantir la conformité entre :

```text
Source ASM

↓

Assembleur

↓

ROM générée

↓

CPU Azure‑8
```

### Priorité de la validation

P1

### Statut de la validation

🔄 En cours : tests nominaux et intégration `.az8` réussis ; validation d’erreurs, audit et conformité ROM → CPU à finaliser

---

## Tests Prévus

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

## Écosystème Azure

### Objectif de l'écosystème

Préparer progressivement :

```text
Azure8-SDK

Azure8-IDE
```

sans implémentation complète durant ce cycle.

---

## Livrables de la version

### Outils

```text
Azure8Assembler
```

---

## Documentation

```text
Azure-8_Assembler_Guide_v1.0.md

Azure-8_Programming_Guide_v1.0.md

Azure-8_ROM_Format_v1.0.md
```

---

## ROMs

```text
Counter

LoopDemo

MemoryDemo

StackDemo

CallDemo
```

---

## Critères de Sortie

La v0.0.5 est terminée lorsque :

☑ Documentation historique harmonisée et certification v0.0.4 rapportées dans T1

☑ Assembleur fonctionnel sur les cas validés

☑ Génération `.az8` validée par tests et essai manuel

☐ ROMs de démonstration créées

☐ Documentation développeur rédigée

☑ Tests assembleur nominaux validés

☐ Aucune régression observée à la validation finale

☑ ISA inchangée au cours des travaux présentés

---

☐ Consolidation fonctionnelle et audit de sécurité terminés

☐ Audit et harmonisation de la documentation actuelle terminés

☐ Refactorisation globale et validation finale réalisées

☐ Optimisations examinées et documentées sur la base de mesures

---

## Préparation de la Suite

Une fois la v0.0.5 validée, le projet pourra étudier :

```text
Azure8-SDK

Azure8-IDE

Débogueur Azure‑8

Outils d'analyse

Intégration avancée AzureLauncher
```

---

### Décision finale

La v0.0.5 transforme Azure‑8 :

```text
de machine virtuelle stable

↓

en plateforme programmable
```

Cette version constitue la fondation de tous les futurs outils de l'écosystème Azure.

---

## Fin du document

Nom du document : Azure-8_Roadmap_v0.0.5.md

Version : v0.0.5

Statut : En cours
