# Azure-8 — Guide utilisateur de l’assembleur

| Métadonnée | Valeur |
| --- | --- |
| Document | `Azure-8_Assembler_User_Guide_v1.0.md` |
| Version du guide | 1.0 |
| Projet | Azure-8 / AzureEngine |
| Composant | AzureASM |
| État | Guide de l’implémentation existante, à maintenir avec les tests |
| Emplacement prévu | `docs/specifications/` |

## 1. Présentation

**AzureASM** est l’assembleur de la machine virtuelle propriétaire Azure-8. Il transforme un programme source en assembleur en un fichier binaire interprétable par l’émulateur Azure-8.

Deux extensions sont retenues :

- **`.a8s`** : source assembleur Azure-8 ;
- **`.az8`** : ROM binaire Azure-8.

Le flux de traitement est : **fichier `.a8s` → Lexer → Parser → Encoder → fichier `.az8`**.

> Une extension `.az8` identifie le fichier comme ROM Azure-8, mais ne constitue pas en elle-même un en-tête ou une signature binaire. L’implémentation actuelle écrit directement les octets générés.

## 2. Prérequis et compilation

L’environnement de développement actuellement utilisé est **Windows**, avec **Visual Studio Code**, le compilateur **MSVC `cl`** et **C++17**.

Depuis la racine du dépôt, dans Visual Studio Code :

1. Ouvrir **Terminal > Run Task…** (ou **Terminal > Exécuter la tâche…** selon la langue de l’interface).
2. Sélectionner la tâche **`Build AzureASM`** définie dans `.vscode/tasks.json`.
3. Vérifier la génération de `build/azureasm.exe` et l’absence d’erreur de compilation.

Cette tâche compile :

- `tools/assembler-cli/main.cpp` ;
- `tools/assembler/Lexer/Lexer.cpp` ;
- `tools/assembler/Parser/Parser.cpp` ;
- `tools/assembler/Encoder/Encoder.cpp` ;
- `tools/assembler/Assembler/Assembler.cpp`.

Le répertoire `build/obj/` doit déjà exister pour recevoir les fichiers objets.

## 3. Utilisation en ligne de commande

Depuis **la racine du dépôt** :

```powershell
.\build\azureasm.exe samples\HelloWorld\HelloWorld.a8s
```

Le CLI attend actuellement **un unique argument**, le chemin d’un fichier source :

```text
azureasm <file.a8s>
```

En cas de succès, il crée un fichier dans le même emplacement que le source, en remplaçant son extension par `.az8`. Exemple de sortie :

```text
Generated: samples\HelloWorld\HelloWorld.az8
```

Si le nombre d’arguments est incorrect ou si l’assemblage échoue, le programme retourne un code de sortie non nul. À ce stade, il n’existe pas d’option CLI permettant de choisir explicitement un autre chemin de sortie.

## 4. Écrire son premier programme

Créer par exemple `samples/HelloWorld/HelloWorld.a8s` :

```asm
MOV A, B
HLT
```

Puis lancer :

```powershell
.\build\azureasm.exe samples\HelloWorld\HelloWorld.a8s
```

Le fichier `HelloWorld.az8` contient alors les octets suivants :

```text
10 00 01 FF
```

- `10` : opcode `MOV` ;
- `00` : registre `A` ;
- `01` : registre `B` ;
- `FF` : opcode `HLT`.

**Attention :** cet exemple illustre l’assemblage et non l’affichage d’un message à l’écran. « HelloWorld » est ici un nom de démonstration.

## 5. Syntaxe assembleur

### 5.1 Instructions prises en charge

| Famille | Instructions | Forme illustrée |
| --- | --- | --- |
| Sans opérande | `NOP`, `HLT`, `RET` | `NOP` |
| Registre / registre | `MOV`, `ADD`, `SUB`, `CMP` | `ADD A, B` |
| Registre seul | `PUSH`, `POP`, `INC`, `DEC` | `PUSH A` |
| Registre / adresse | `LOAD`, `STORE` | `LOAD A, 1000h` |
| Adresse seule | `CALL`, `JMP`, `JZ`, `JNZ` | `JMP 4000h` |

Les registres reconnus sont **A, B, C et D**. La virgule sépare les deux opérandes lorsqu’ils sont requis.

### 5.2 Valeurs numériques

Le Lexer reconnaît notamment les valeurs **décimales** (`0`, `42`, `255`) et **hexadécimales** avec suffixe `h` (`00h`, `FFh`, `1000h`, `FFFFh`). Les adresses sont encodées sur 16 bits en ordre **little-endian** (octet faible puis octet fort).

Exemple :

```asm
LOAD A, 1000h
```

produit :

```text
11 00 00 10
```

Les contraintes exactes de plage des opérandes ne sont pas à déduire de ces seuls exemples : un contrôle explicite des dépassements et des erreurs de syntaxe reste nécessaire dans l’assembleur.

### 5.3 Casse et commentaires

Les mnémoniques et les registres sont reconnus sans distinction de casse ; par exemple `mov a, b` et `MOV A, B` sont destinés à être interprétés de la même façon.

Le caractère `;` introduit un commentaire, comme dans :

```asm
LOAD A, 1000h ; lecture mémoire
```

**Réserve sur la version actuelle :** la suppression des commentaires a été implémentée par recherche du premier `;` dans la chaîne source. La gestion de commentaires sur plusieurs lignes doit donc être consolidée et testée avant de la déclarer fiable dans un programme multiligne.

### 5.4 Fonctionnalités hors périmètre

La première version ne prévoit pas les **labels**, les **macros**, les **directives** ni les **inclusions de fichiers**. Le token `COLON` a été réservé à une éventuelle évolution future, sans signifier que les labels sont pris en charge.

## 6. Exemples d’encodage

| Ligne source | Octets produits |
| --- | --- |
| `NOP` | `00` |
| `HLT` | `FF` |
| `RET` | `23` |
| `MOV A, B` | `10 00 01` |
| `ADD A, B` | `32 00 01` |
| `SUB A, B` | `33 00 01` |
| `CMP A, B` | `40 00 01` |
| `PUSH A` | `20 00` |
| `POP A` | `21 00` |
| `INC A` | `30 00` |
| `DEC A` | `31 00` |
| `LOAD A, 1000h` | `11 00 00 10` |
| `STORE A, 2000h` | `12 00 00 20` |
| `CALL 2000h` | `22 00 20` |
| `JMP 4000h` | `41 00 40` |
| `JZ 4000h` | `42 00 40` |
| `JNZ 4000h` | `43 00 40` |

Ces octets correspondent à la table d’opcodes vérifiée lors du développement contre l’ISA et l’implémentation CPU.

## 7. Utilisation depuis du code C++

La façade `Assembler` permet d’obtenir directement les octets en mémoire :

```cpp
#include "tools/assembler/Assembler/Assembler.h"

Assembler assembler;
auto rom = assembler.Assemble("MOV A, B\nHLT\n");
```

Elle propose aussi les deux formes suivantes :

```cpp
auto rom = assembler.AssembleFile("program.a8s");

bool ok = assembler.AssembleFile(
    "program.a8s",
    "program.az8"
);
```

La première lit le source et retourne un `std::vector<u8>` ; la seconde écrit les octets dans le fichier indiqué et retourne un booléen. L’extension `.az8` est la convention adoptée, sans validation stricte de l’extension par cette API.

## 8. Vérification et tests

La tâche **`Build Tests`** de `.vscode/tasks.json` compile la suite `AzureEngineTests.exe`, y compris les tests Lexer, Parser, Encoder et Assembler.

Les tests d’intégration existants comprennent :

- programmes sans opérande ;
- opérations sur registres ;
- accès mémoire et adresses 16 bits ;
- contrôle de flux ;
- lecture d’un fichier `.a8s` ;
- écriture et relecture de la ROM `.az8`.

Exécuter les tests après une modification du Lexer, du Parser, de l’Encoder ou de la façade :

```powershell
.\build\AzureEngineTests.exe
```

Le résultat de validation communiqué pour ces étapes contient :

```text
[PASS] Lexer
[PASS] Parser
[PASS] Encoder
[PASS] Assembler
Assembler Tests Passed
All tests passed successfully.
```

Cela confirme les **cas effectivement testés** ; cela ne démontre pas encore la robustesse face à toutes les entrées invalides.

## 9. Limites connues et vérifications à prévoir

Avant de présenter AzureASM comme une première version entièrement stabilisée :

1. **Commentaires multilignes :** fiabiliser le retrait des commentaires ligne par ligne.
2. **Parser :** vérifier qu’il consomme correctement toutes les séquences de tokens et qu’il rejette des formes mal construites au lieu de les ignorer.
3. **Nombres :** contrôler les dépassements de la plage 16 bits et les valeurs incompatibles avec le format d’une instruction.
4. **Encoder :** rejeter explicitement les registres ou opérandes invalides, et les nombres d’opérandes incorrects.
5. **Fichiers :** distinguer une erreur de lecture, une source vide et un échec d’assemblage ; ne pas laisser de ROM partielle ou trompeuse après erreur.
6. **CLI :** ajouter des diagnostics plus informatifs et vérifier les chemins de fichiers inhabituels.

Ces points sont des **travaux de consolidation proposés** ; ils ne sont pas indiqués comme résolus par les tests disponibles.

## 10. Documents de référence du projet

- `docs/specifications/Azure-8_Assembler_Syntax_v1.0.md`
- `docs/specifications/Azure-8_Assembler_Specification_v1.0.md`
- `docs/specifications/Azure-8_Assembler_Architecture_v1.0.md`
- `docs/specifications/Azure-8_Instruction_Set_v0.0.3.md`
- `docs/roadmap/Azure-8_Roadmap_v0.0.5.md`

Le présent guide décrit **ce qui a été développé et observé dans les tests transmis**, tout en séparant les limitations et améliorations futures.
