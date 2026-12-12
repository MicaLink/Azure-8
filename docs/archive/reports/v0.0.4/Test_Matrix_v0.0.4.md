# Test Matrix v0.0.4

Projet : Azure-8

Version : v0.0.4

Type : Matrice de Couverture des Tests

Statut : Historique

Version suivante : v0.0.5

---

## Objectif

Le présent document fournit une vue consolidée de la couverture de test du projet Azure‑8.

Il sert à :

- inventorier les tests existants ;
- identifier les composants couverts ;
- identifier les zones insuffisamment testées ;
- préparer les travaux de consolidation de la v0.0.4 ;
- orienter les futures campagnes de refactorisation.

Ce document ne mesure pas le pourcentage de couverture.

Il identifie uniquement la présence ou l'absence de scénarios de test observés.

---

## Périmètre

Le rapport couvre :

- CPU ;
- mémoire ;
- pile ;
- FLAGS ;
- instructions ;
- mécanismes de protection.

---

## Matrice Composants → Tests

### CPU

| Fonctionnalité | Test |
| ---------- | ---------- |
| Reset CPU | TestCPU.cpp |
| Registres | TestCPU.cpp |
| FLAGS | TestFlags.cpp |
| État HALT | TestCPU.cpp |

Statut :

✅ Couverture consolidée

---

### Mémoire

| Fonctionnalité | Test |
| ---------- | ---------- |
| Read8 | TestMemory.cpp |
| Write8 | TestMemory.cpp |
| Read16 | TestMemory.cpp |
| Write16 | TestMemory.cpp |

Statut :

✅ Couverture validée

TestMemoryBoundary.cpp
✅ Résolu

---

### Pile

| Fonctionnalité | Test |
| ---------- | ---------- |
| Push8 | TestStack.cpp |
| Pop8 | TestStack.cpp |
| Push16 | TestStack.cpp |
| Pop16 | TestStack.cpp |

Statut :

✅ Couverture validée

TestStackOverflow.cpp
✅ Résolu

TestStackUnderflow.cpp
✅ Résolu

---

## Matrice ISA → Tests

### Contrôle CPU

| Instruction | Test |
| ---------- | ---------- |
| NOP | TestInstructionNOP.cpp |
| HLT | TestInstructionHLT.cpp |

Statut :

✅ Tests identifiés

---

### Manipulation de Données

| Instruction | Test |
| ---------- | ---------- |
| MOV | TestInstructionMOV.cpp |
| LOAD | TestInstructionLOAD.cpp |
| STORE | TestInstructionSTORE.cpp |

Statut :

✅ Tests identifiés

---

### Gestion de Pile

| Instruction | Test |
| ---------- | ---------- |
| PUSH | TestInstructionPUSH.cpp |
| POP | TestInstructionPOP.cpp |
| CALL | TestInstructionCALL.cpp |
| RET | TestInstructionRET.cpp |

Statut :

✅ Tests identifiés

---

### Arithmétique

| Instruction | Test |
| ---------- | ---------- |
| INC | TestInstructionINC.cpp |
| DEC | TestInstructionDEC.cpp |
| ADD | TestInstructionADD.cpp |
| SUB | TestInstructionSUB.cpp |

Statut :

✅ Tests identifiés

---

### Comparaison

| Instruction | Test |
| ---------- | ---------- |
| CMP | TestInstructionCMP.cpp |

Statut :

✅ Test identifié

---

### Branchements

| Instruction | Test |
| ---------- | ---------- |
| JMP | TestInstructionJMP.cpp |
| JZ | TestInstructionJZ.cpp |
| JNZ | TestInstructionJNZ.cpp |

Statut :

✅ Tests identifiés

---

## Matrice FLAGS → Tests

### ZERO

| Instruction | Couverture |
| ---------- | ---------- |
| INC | ✅ |
| DEC | ✅ |
| ADD | ✅ |
| SUB | ✅ |
| CMP | ✅ |

---

### NEGATIVE

| Instruction | Couverture |
| ---------- | ---------- |
| INC | ✅ |
| DEC | ✅ |
| ADD | ✅ |
| SUB | ✅ |
| CMP | ✅ |

---

### CARRY

| Instruction | Couverture |
| ---------- | ---------- |
| ADD | ✅ |
| SUB | ✅ |
| CMP | ✅ |

---

### OVERFLOW

| Instruction | Couverture |
| ---------- | ---------- |
| INC | ✅ |
| DEC | ✅ |
| ADD | ✅ |
| SUB | ✅ |

Observations :

Des scénarios dédiés ont été implémentés
et validés pour les instructions concernées.

La couverture OVERFLOW est désormais démontrée.

---

## Matrice Protections → Tests

| Protection | Test Existant |
| ---------- | ---------- |
| Opcode invalide | ✅ TestInvalidOpcode.cpp |
| Registre invalide | ✅ TestInvalidRegister.cpp |
| Stack Overflow | ✅ TestStackOverflow.cpp |
| Stack Underflow | ✅ TestStackUnderflow.cpp |
| MAX_CYCLES | ✅ TestMaxCycles.cpp |
| ROM surdimensionnée | ✅ TestLargeROM.cpp |

---

## Tests de Consolidation Planifiés

### Tests de Consolidation Réalisés

| Test | Objectif |
| ---------- | ---------- |
| TestStackOverflow.cpp | Validation Stack Overflow |
| TestStackUnderflow.cpp | Validation Stack Underflow |
| TestMaxCycles.cpp | Validation MAX_CYCLES |
| TestLargeROM.cpp | Validation ROM surdimensionnée |
| TestMemoryBoundary.cpp | Validation frontières mémoire |

---

## Zones Prioritaires

Aucune zone prioritaire ouverte.

---

## Synthèse

### Couverture Observée

✅ CPU

✅ Mémoire

✅ Pile

✅ Instructions principales

✅ FLAGS de base

---

## Critères de Validation

La matrice sera considérée comme satisfaisante lorsque :

✅ Couverture CPU consolidée

✅ Couverture mémoire validée

✅ Couverture pile validée

✅ Couverture FLAGS validée

✅ OVERFLOW démontré

✅ Tests de robustesse présents

✅ Tests de consolidation présents

✅ Matrice complète

---

## Décision

Résultat :

☒ Inventaire réalisé
☒ Couverture validée
☒ Couverture consolidée
☒ Matrice complète
☒ Clôture validée

Note historique :

Ce rapport a été rédigé avant la formalisation
de la séparation AzureEngine / AzureLauncher.

---

**Fin du document**  
**Test_Matrix_v0.0.4.md**  
**Version : v0.0.4**  
**Statut : Historique**
