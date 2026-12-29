# Azure-8 — Roadmap v0.0.5

> **Document de suivi détaillé** — Les cases cochées correspondent aux validations explicitement rapportées ou aux clôtures documentaires historiques. Une compilation réussie ne vaut pas validation fonctionnelle de tous les scénarios.

| Métadonnée | Valeur |
| --- | --- |
| Projet | Azure-8 (module de l'écosystème Azure) |
| Version cible | v0.0.5 |
| Version précédente | v0.0.4, stable et archivée |
| Statut | **En cours — non publiée** |
| Nature | Outillage, harmonisation, consolidation et validation |
| Chemin | `docs/roadmap/Azure-8_Roadmap_v0.0.5.md` |
| Priorité actuelle | **T2.7.2 — diagnostics syntaxiques et usage manuel du CLI** |

## 1. Vision de la version

La v0.0.5 doit permettre de programmer Azure-8 à partir de sources assembleur sans composer les ROM manuellement. Azure-8 reste une machine virtuelle propriétaire 8 bits, distincte des machines historiques. AzureEngine porte le moteur et les outils ; AzureLauncher regroupera les émulateurs et leurs plugins.

### 1.1. Principes directeurs

- [x] Exploiter l'ISA existante avant de l'étendre : décision architecturale.
- [x] Maintenir la séparation AzureEngine / AzureLauncher / Azure-8 : décision architecturale.
- [x] Adopter `.a8s` pour les sources et `.az8` pour les ROM : décision actée.
- [x] Conserver les commentaires du code en français : convention actée.
- [ ] Vérifier, à la clôture, que toutes les modifications respectent ces décisions.

### 1.2. Hors périmètre de v0.0.5

- [x] Pas de nouvelles instructions, registres ou FLAGS : restriction décidée.
- [x] Pas de DMA, MMU, interruptions, audio, système graphique ou nouveaux périphériques : restriction décidée.
- [x] Pas de refonte du CPU pendant ce cycle : restriction décidée.
- [x] Pas de labels dans la première version d'AzureASM : restriction décidée.
- [x] SDK et IDE complets reportés après stabilisation du cœur et des outils : décision actée.

## 2. Tableau de bord de progression

**Légende :** `[x]` réalisé ou validé avec preuve ; `[ ]` non réalisé, non vérifié ou non confirmé. Les mentions *partiel* ne constituent pas une clôture.

| Lot | Priorité | Statut observé | Prochaine condition de passage |
| --- | --- | --- | --- |
| T1 — Harmonisation historique | P1 | Réalisé selon les archives | Préserver les références |
| T2.1–T2.6 — Socle assembleur | P1 | Implémenté, tests nominaux réussis | Compléter les cas négatifs |
| **T2.7.2 — Syntaxe et CLI** | **P1** | **En cours** | Familles syntaxiques, bornes et CLI manuel |
| T2.7.3 — Publication des ROM | P1 | Scénarios courants testés ; audit incomplet | Reporter risques avancés à T2.8 |
| T2.7.4 — Renommage Azure8ASM | P1 | Planifié | Renommer et rejouer les tests |
| T2.8 — Audit sécurité | P1 | Préparation partielle | Audit systématique ultérieur |
| T2.9 — Refactorisation des tests | P1 | À réaliser | Préserver tous les tests existants |
| T2.10 — Optimisation | P2 | À réaliser | Mesures avant/après |
| T3 — ROM de démonstration | P2 | À réaliser | ROM exécutées et validées |
| T4 — Documentation développeur | P2 | À réaliser | Guides cohérents avec le code |
| T5 — Validation de bout en bout | P1 | Partielle | Source → ROM → CPU pour chaque instruction |

## 3. T1 — Harmonisation documentaire historique

**Priorité P1 — Statut : clôturé selon les documents historiques.**

### T1.1 — v0.0.1

- [x] Harmonisation de la présentation et des métadonnées.
- [x] Mise à jour des références.
- [x] Harmonisation de la roadmap v0.0.1.
- [x] Harmonisation de la spécification technique v0.0.1.
- [x] Ajout du contexte AzureEngine / AzureLauncher.

### T1.2 — v0.0.2

- [x] Harmonisation de la présentation et des métadonnées.
- [x] Mise à jour des références.
- [x] Harmonisation de la roadmap v0.0.2.
- [x] Harmonisation de la spécification technique v0.0.2.
- [x] Ajout du contexte AzureEngine / AzureLauncher.

### T1.3 — v0.0.3

- [x] Roadmap : `Azure-8_Roadmap_v0.0.3.md`.
- [x] Critères : `Release_Criteria_v0.0.3.md`.
- [x] Checklist : `Azure-8_v0.0.3_Release_Checklist.md`.
- [x] Notes : `Azure-8_v0.0.3_Release_Notes.md`.
- [x] Rapport : `Release_Report_v0.0.3.md`.
- [x] Cohérence : `Architecture_Consistency_Report_v0.0.3.md`.
- [x] Audit documentaire : `Documentation_Audit_v0.0.3.md`.
- [x] Audit qualité : `Quality_Audit_v0.0.3.md`.
- [x] Audit sécurité : `Security_Audit_v0.0.3.md`.
- [x] Métadonnées, références, terminologie et archivage déclarés harmonisés.

### T1.4 — Certification des archives v0.0.4

- [x] `Azure-8_Roadmap_v0.0.4.md`.
- [x] `Arithmetic_Flag_Validation_Plan_v0.0.4.md`.
- [x] `Core_Consolidation_Report_v0.0.4.md`.
- [x] `Core_Review_Report_v0.0.4.md`.
- [x] `CPU_Modularization_Report_v0.0.4.md`.
- [x] `CPU_Refactoring_Checklist_v0.0.4.md`.
- [x] `Documentation_Audit_Checklist_v0.0.4.md`.
- [x] `Flag_Coverage_Report_v0.0.4.md`.
- [x] `Technical_Debt_Report_v0.0.4.md`.
- [x] `Test_Matrix_v0.0.4.md`.
- [x] Archives v0.0.4 déclarées certifiées et cycle précédent clôturé.

## 4. T2 — Assembleur officiel Azure-8

**Priorité P1 — Statut : en cours.**

### 4.1. Architecture et conventions

```text
programme.a8s
    |
    v
Lexer -> Parser -> Encoder -> Assembler -> CLI
                                      |
                                      v
                                programme.az8
```

- [x] Lexer présent.
- [x] Parser présent.
- [x] Encoder présent.
- [x] Façade Assembler présente.
- [x] CLI Windows compilable avec MSVC et C++17.
- [x] Suite de tests `AzureEngineTests.exe` exécutée avec succès sur les scénarios existants.
- [ ] Grammaire complète de première version validée pour toutes les erreurs.
- [ ] Nommage final `Azure8ASM` appliqué et vérifié.

### 4.2. Jeu d'instructions de référence

| Famille | Instructions | Format observé dans le Parser |
| --- | --- | --- |
| Sans opérande | `NOP`, `HLT`, `RET` | Aucun |
| Registre unique | `PUSH`, `POP`, `INC`, `DEC` | Registre |
| Deux registres | `MOV`, `ADD`, `SUB`, `CMP` | Registre, virgule, registre |
| Registre + adresse | `LOAD`, `STORE` | Registre, virgule, nombre |
| Adresse unique | `CALL`, `JMP`, `JZ`, `JNZ` | Nombre |

**Remarque :** le Parser actuel attend deux registres pour `MOV`. La forme `MOV A, 0xFF` ne doit pas être considérée comme autorisée sans évolution explicite de la grammaire.

### 4.3. T2.1 à T2.6 — Fondations de l'assembleur

- [x] Reconnaissance des instructions existantes dans le Lexer et le Parser.
- [x] Encodage nominal des 17 instructions présent.
- [x] Génération d'une ROM `.az8` par le CLI démontrée.
- [x] Tests Lexer, Parser, Encoder et Assembler affichés `[PASS]`.
- [ ] Vérification exhaustive des limites et des erreurs.
- [ ] Validation de toutes les instructions par exécution d'une ROM sur le CPU.

### 4.4. T2.7.1 — Infrastructure de diagnostic

**Statut : mécanismes en place, couverture partielle.**

- [x] `ParseResult` expose `success`, `instructions`, `error`, `line`, `column`.
- [x] Une erreur du Parser vide les instructions partielles dans le scénario testé.
- [x] `AssembleResult` expose les octets et le diagnostic.
- [x] `AssembleDetailed()` transmet le diagnostic du Parser.
- [x] `AssembleFileDetailed()` transmet les erreurs de lecture et de syntaxe.
- [x] Surcharge `std::wstring` ajoutée pour les chemins Unicode Windows.
- [x] CLI affiche fichier, ligne, colonne et erreur dans le cas `MOV A`.
- [ ] Vérifier la précision du diagnostic pour chaque famille d'erreurs.
- [ ] Vérifier les cas où le Lexer échoue avant le Parser.

### 4.5. T2.7.2 — Erreurs syntaxiques et comportement manuel du CLI

**Statut : EN COURS — priorité de travail actuelle.**

#### A. Scénarios déjà validés

- [x] `NOP` / `MOV A` / `HLT` : opérande manquant sur la ligne 2, colonne 1.
- [x] Aucun octet partiel renvoyé par la façade pour ce scénario.
- [x] Diagnostic transmis jusqu'au CLI ; code de sortie `1`.
- [x] Fichier source inexistant : échec et message de lecture.
- [x] `NOP` / `HLT` : ROM créée, code de sortie `0`.
- [x] Erreur syntaxique : aucune nouvelle ROM publiée dans le test effectué.

#### B. Famille sans opérande

- [ ] `NOP A` : refus de l'opérande supplémentaire.
- [ ] `HLT A` : refus de l'opérande supplémentaire.
- [ ] `RET A` : refus de l'opérande supplémentaire.
- [ ] Position exacte du token superflu.
- [ ] Absence de ROM nouvelle ou partielle après erreur.

#### C. Famille à registre unique

- [ ] `PUSH` sans registre.
- [ ] `POP` sans registre.
- [ ] `INC` sans registre.
- [ ] `DEC` sans registre.
- [ ] Registre inconnu ou mauvais type.
- [ ] Opérande supplémentaire après un registre valide.
- [ ] Position et message exacts pour chaque cas.

#### D. Famille à deux registres

- [x] `MOV A` : instruction incomplète détectée.
- [ ] `MOV` sans aucun opérande.
- [ ] `MOV A B` : virgule absente.
- [ ] `MOV A,` : deuxième registre absent.
- [ ] `MOV X, B` : registre inconnu.
- [ ] `MOV A, B, C` : opérande en trop.
- [ ] Reproduire les catégories pertinentes pour `ADD`.
- [ ] Reproduire les catégories pertinentes pour `SUB`.
- [ ] Reproduire les catégories pertinentes pour `CMP`.
- [ ] Vérifier la position et la propagation CLI.

#### E. Famille registre + adresse

- [ ] `LOAD` et `STORE` sans opérande.
- [ ] Registre absent ou incorrect.
- [ ] Virgule absente.
- [ ] Adresse absente.
- [ ] Adresse remplacée par un registre.
- [ ] Opérande supplémentaire.
- [ ] Adresse hors plage rejetée avant encodage.

#### F. Famille adresse unique

- [ ] `CALL` sans adresse ou avec type incorrect.
- [ ] `JMP` sans adresse ou avec type incorrect.
- [ ] `JZ` sans adresse ou avec type incorrect.
- [ ] `JNZ` sans adresse ou avec type incorrect.
- [ ] Opérande supplémentaire.
- [ ] Adresse hors plage et position du diagnostic.

#### G. Lexer et structure des sources

- [ ] Mnémonique inconnu.
- [ ] Token inattendu en début de ligne.
- [ ] Littéral numérique malformé.
- [ ] Virgule isolée ou ponctuation incorrecte.
- [ ] Erreur après plusieurs lignes valides.
- [ ] Fichier ne contenant que des espaces ou commentaires.
- [ ] Vérifier que les commentaires et retours à la ligne ne créent pas de faux opérandes.

#### H. Largeurs et bornes numériques

**Architecture à respecter :** données des registres généraux A/B/C/D sur 8 bits ; adresses et PC/SP sur 16 bits. L'identifiant encodé d'un registre est distinct de la largeur de ses données.

- [ ] Examiner `Lexer.cpp` et `Token.h` : stockage et conversion des nombres, dépassements et erreurs.
- [ ] Vérifier `0x0000` comme adresse minimale.
- [ ] Vérifier `0xFFFF` comme adresse maximale.
- [ ] Refuser `0x10000` avec diagnostic explicite, sans troncature.
- [ ] Vérifier les limites des valeurs 8 bits là où la grammaire les autorise réellement.
- [ ] Vérifier que les registres A/B/C/D sont correctement identifiés et encodés.
- [ ] Vérifier les deux octets d'une adresse et l'ordre faible puis fort.
- [ ] Vérifier le comportement des nombres décimaux, hexadécimaux et malformés selon la syntaxe supportée.
- [ ] Vérifier qu'aucune conversion vers `u16` n'efface silencieusement un dépassement.

#### I. Utilisation manuelle du CLI

- [ ] Aucun argument : aide et code d'échec.
- [ ] Trop d'arguments : aide et code d'échec.
- [x] Source inexistante : erreur de lecture constatée.
- [ ] Fichier vide : comportement à décider, documenter et tester.
- [ ] Extension incorrecte : politique à décider et tester.
- [ ] Chemin avec espaces : vérifier le comportement.
- [x] Chemin accentué : génération et affichage console testés.
- [x] Sortie native UTF-8 redirigée : octets `C3-A9` constatés pour `é`.
- [ ] Erreur lexicale : diagnostic et code de retour.
- [x] Erreur syntaxique `MOV A` : diagnostic et code `1`.
- [x] Programme valide `NOP` / `HLT` : code `0` et ROM présente.
- [ ] Contrôler la cohérence des messages et de la documentation d'aide.

#### J. Procédure de validation de chaque scénario

- [ ] Ajouter un test ciblé au fichier de tests approprié.
- [ ] Compiler avec la tâche **Build Tests**.
- [ ] Exécuter `build/AzureEngineTests.exe`.
- [ ] Vérifier le diagnostic (message, ligne, colonne).
- [ ] Vérifier l'absence de sortie partielle.
- [ ] Exécuter le CLI sur un `.a8s` réel lorsque pertinent.
- [ ] Consigner la preuve de réussite avant de cocher le scénario.

**Ordre immédiat :** commencer par l'examen de `Lexer.cpp` et `Token.h` pour les bornes numériques, puis reprendre les familles syntaxiques un cas à la fois. Aucun test non exécuté ne doit être déclaré validé.

### 4.6. T2.7.3 — Publication des fichiers

**Statut : parcours courants testés, audit avancé reporté à T2.8.**

- [x] Création d'une nouvelle ROM `.az8`.
- [x] Remplacement d'une ROM existante avec empreinte modifiée.
- [x] Préservation d'une ROM après erreur syntaxique.
- [x] Refus d'une destination correspondant à un répertoire.
- [x] Refus de remplacement sous verrou exclusif.
- [x] Nettoyage observable après remplacement refusé.
- [x] Deux processus produisant la même ROM : codes `0`, résultat `00-FF`.
- [x] Essai de concurrence A/B : ROM finale `00-00-FF`, sans mélange observé.
- [x] `CREATE_NEW`, `WriteFile`, `FlushFileBuffers`, `ReplaceFileW`, `MoveFileExW` présents.
- [x] `CleanupTemporaryFile()` intégré, avec avertissement en cas d'échec de suppression.
- [x] `FILE_ATTRIBUTE_REPARSE_POINT` contrôlé dans le code.
- [ ] Refus d'un lien symbolique direct testé : bloqué par les privilèges Windows.
- [ ] Jonctions et points de réanalyse dans les répertoires parents.
- [ ] Conditions TOCTOU et modifications concurrentes malveillantes.
- [ ] Échecs partiels de `ReplaceFileW` et stratégie de récupération.
- [ ] Échec réel de `DeleteFileW` reproduit et analysé.
- [ ] Garantie de durabilité en cas de panne : non établie.

`PublishROM()` et la coordination des écrivains ont un **contrat proposé seulement**, aucune implémentation validée. Ne pas prolonger cet audit au détriment de T2.7.2.

### 4.7. T2.7.4 — Renommage Azure8ASM

**Statut : planifié après stabilisation de la syntaxe.**

- [x] Nom cible **Azure8ASM** retenu comme orientation.
- [ ] Renommer `azureasm.exe` en `azure8asm.exe`.
- [ ] Adapter les tâches de compilation VS Code.
- [ ] Adapter les messages d'aide et diagnostics.
- [ ] Adapter les références dans la documentation.
- [ ] Vérifier les chemins et scripts de test.
- [ ] Rejouer les tests complets et le CLI.

Ne pas présumer de la syntaxe, des extensions ou des assembleurs d'une future machine Azure-16.

### 4.8. T2.8 — Audit de sécurité

**Priorité P1 — Statut : à réaliser ; risques pré-identifiés.**

- [ ] Auditer les entrées et les erreurs du Lexer, Parser, Encoder et CLI.
- [ ] Auditer les dépassements numériques, limites mémoire et tailles.
- [ ] Auditer les chemins, liens, jonctions, fichiers temporaires et droits d'accès.
- [ ] Examiner les garanties réelles des API Windows et les conditions TOCTOU.
- [ ] Examiner la récupération après publication partielle et les fichiers résiduels.
- [ ] Étudier fuzzing, analyse statique et tests négatifs reproductibles.
- [ ] Consigner gravité, preuve, correction et validation de chaque risque.
- [ ] Définir le périmètre minimal d'**AzureSecurity** : validation des entrées, chemins, fichiers temporaires, publication et diagnostics.
- [ ] Étudier dépôt GitHub public, licence et politique de signalement de vulnérabilités, sans supposer qu'ils existent.

AzureSecurity serait une bibliothèque indépendante, open source, développée uniquement pour les besoins réels de l'écosystème, en C++ proche du C, C ou assembleur si justifié. Ne pas réinventer la cryptographie ni promettre une sécurité absolue.

### 4.9. T2.9 — Refactorisation globale des tests

**Priorité P1 — Statut : à réaliser.**

- [ ] Inventorier tous les tests CPU, mémoire, pile, flags, protections et assembleur.
- [ ] Préserver les scénarios et assertions existants.
- [ ] Harmoniser les conventions, diagnostics et codes de retour.
- [ ] Séparer clairement tests nominaux, limites et erreurs.
- [ ] Vérifier la reproductibilité des tests de fichiers.
- [ ] Rejouer la suite complète après chaque refactorisation.

### 4.10. T2.10 — Optimisations mesurées

**Priorité P2 — Statut : à réaliser.**

- [ ] Mesurer les performances de référence en Release.
- [ ] Identifier les points coûteux avant d'optimiser.
- [ ] Comparer chaque optimisation à la référence.
- [ ] Tester l'absence de régression fonctionnelle et de sécurité.
- [ ] N'utiliser C ou assembleur natif que lorsque les mesures justifient leur intérêt.

## 5. T3 — ROM de démonstration

**Priorité P2 — Statut : à réaliser.**

- [ ] `Counter` : compteur simple.
- [ ] `LoopDemo` : boucles et branchements.
- [ ] `MemoryDemo` : accès mémoire.
- [ ] `StackDemo` : pile et sous-routines.
- [ ] `CallDemo` : `CALL` / `RET`.
- [ ] Assembler et exécuter chaque démonstration sur Azure-8.
- [ ] Documenter les résultats attendus et observés.

Pong et Snake restent des démonstrations envisagées pour la version 1.0, pas des livrables confirmés de v0.0.5.

## 6. T4 — Documentation développeur

**Priorité P2 — Statut : à réaliser.**

- [ ] `Azure-8_Assembler_Guide_v1.0.md`.
- [ ] `Azure-8_Programming_Guide_v1.0.md`.
- [ ] `Azure-8_ROM_Format_v1.0.md`.
- [ ] Documenter `.a8s`, `.az8`, l'ISA et les limites de la grammaire.
- [ ] Documenter les diagnostics, les codes de retour et les exemples CLI.
- [ ] Documenter l'absence de labels dans la première version.
- [ ] Vérifier chaque exemple avec la version réellement compilée.

## 7. T5 — Validation de bout en bout

**Priorité P1 — Statut : partiel.**

Objectif : **source `.a8s` → assembleur → ROM `.az8` → CPU Azure-8**.

| Instruction | Encodage nominal existant | Test de bout en bout à confirmer |
| --- | --- | --- |
| NOP | Oui | [ ] |
| HLT | Oui | [ ] |
| MOV | Oui | [ ] |
| LOAD | Oui | [ ] |
| STORE | Oui | [ ] |
| PUSH | Oui | [ ] |
| POP | Oui | [ ] |
| CALL | Oui | [ ] |
| RET | Oui | [ ] |
| INC | Oui | [ ] |
| DEC | Oui | [ ] |
| ADD | Oui | [ ] |
| SUB | Oui | [ ] |
| CMP | Oui | [ ] |
| JMP | Oui | [ ] |
| JZ | Oui | [ ] |
| JNZ | Oui | [ ] |

Les noms historiques `TestAssemblerNOP` à `TestAssemblerJNZ` sont des objectifs de couverture, pas la preuve que toutes ces fonctions de test existent déjà indépendamment.

- [ ] Tester les valeurs limites et les erreurs associées.
- [ ] Vérifier les octets attendus de chaque ROM.
- [ ] Exécuter les ROM sur le CPU virtuel.
- [ ] Vérifier les résultats et l'absence de régression.

## 8. Livrables et préparation de la suite

- [ ] Assembleur stabilisé et renommé Azure8ASM.
- [ ] ROM de démonstration T3 validées.
- [ ] Guides T4 terminés.
- [ ] Matrice T5 complétée.
- [ ] Étudier ensuite Azure8-SDK, Azure8-IDE, débogueur et outils d'analyse.
- [ ] Étudier plus tard l'intégration avancée à AzureLauncher.
- [ ] Préparer AzureSecurity pendant l'audit, sans créer prématurément une bibliothèque générique.

## 9. Checklist de sortie v0.0.5

- [x] T1 déclaré clôturé dans la documentation historique.
- [ ] T2.7.2 : erreurs syntaxiques et comportements CLI couverts et validés.
- [ ] Contrôles numériques 8/16 bits et encodages validés.
- [ ] Renommage Azure8ASM réalisé et validé.
- [ ] Audit T2.8 terminé, risques résiduels consignés.
- [ ] Refactorisation T2.9 terminée et testée.
- [ ] Optimisations T2.10 documentées si retenues.
- [ ] ROM de démonstration créées et validées.
- [ ] Documentation développeur terminée.
- [ ] Tests de bout en bout T5 réussis.
- [ ] Suite complète exécutée sur la version candidate.
- [ ] ISA inchangée.
- [ ] Critères de release approuvés et version officiellement clôturée.

## 10. Journal de validation et prochaine action

### Preuves déjà communiquées

- Tests de l'assembleur : `[PASS] Lexer`, `[PASS] Parser`, `[PASS] Encoder`, `[PASS] Assembler`.
- Test d'erreur `MOV A` : ligne 2, colonne 1 ; code CLI `1`.
- Test valide `NOP` / `HLT` : ROM générée ; code `0`.
- Test de concurrence identique : ROM finale `00-FF`, empreinte SHA-256 relevée.
- Test de concurrence A/B : ROM finale `00-00-FF`, conforme à B sur cet essai.
- Test de remplacement verrouillé : refus, code `1`, ROM préservée.
- Test Unicode natif : `é` encodé en UTF-8 `C3-A9`.
- Test de lien symbolique direct : **non exécuté**, création refusée par Windows faute de privilèges.

### Action immédiate

1. Examiner `tools/assembler/Lexer/Lexer.cpp` et `tools/assembler/Lexer/Token.h`.
2. Définir le premier test numérique de borne 16 bits sans inventer la grammaire.
3. Corriger uniquement le problème démontré, puis compiler et exécuter les tests.
4. Reprendre les erreurs syntaxiques famille par famille, puis l'usage manuel du CLI.
5. Reporter les protections avancées de publication et AzureSecurity à T2.8.

**Décision : v0.0.5 reste en cours. Aucune clôture anticipée.**

---

**Fin du document** — `Azure-8_Roadmap_v0.0.5.md` — Document de suivi détaillé.
