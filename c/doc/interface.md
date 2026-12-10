# Bibliothèques C : symboles, visibilité et interfaces publiques

## 1. Introduction

Lorsqu'on développe une bibliothèque en C, il est important de distinguer :

- Les fonctions publiques, destinées aux utilisateurs de la bibliothèque.
- Les fonctions privées, réservées à son implémentation.
- Les symboles définis et indéfinis.
- La visibilité des symboles lors de l'édition de liens.

Ces notions concernent aussi bien les fichiers objets `.o` que les bibliothèques statiques `.a` et les bibliothèques partagées `.so`.

---

## 2. Les symboles dans les fichiers objets

La commande `nm` permet d'examiner les symboles présents dans un fichier objet ou une bibliothèque.

```bash
nm fichier.o
nm libcalcul.a
nm libcalcul.so
```

### 2.1 Principaux types de symboles

| Symbole | Signification |
|---------|---------------|
| T | Fonction globale définie dans la section `.text` |
| t | Fonction locale définie dans la section `.text` |
| U | Symbole indéfini, à résoudre lors de l'édition de liens |
| D | Donnée globale initialisée |
| d | Donnée locale initialisée |
| B | Donnée globale non initialisée |
| b | Donnée locale non initialisée |
| R | Donnée globale en lecture seule |
| W | Symbole faible (weak) |

Les lettres majuscules correspondent généralement aux symboles globaux.

Les lettres minuscules correspondent généralement aux symboles locaux.

Certaines catégories, notamment les symboles faibles, constituent des exceptions.

### 2.2 Exemple

```c
static int addition(int a, int b)
{
    return a + b;
}

int calculer(int a, int b)
{
    return addition(a, b);
}
```

Compilation :

```bash
gcc -c calcul.c -o calcul.o
```

Inspection :

```bash
nm calcul.o
```

Résultat typique :

```text
0000000000000000 t addition
0000000000000014 T calculer
```

Interprétation :

- `addition` est locale au fichier objet.
- `calculer` possède une liaison externe.
- `calculer` peut être référencée depuis un autre fichier objet.

Les adresses et la présence des symboles peuvent varier selon les options de compilation.

---

## 3. Fonctions privées et fonctions publiques

### 3.1 Fonction privée

Une fonction déclarée `static` au niveau du fichier possède une liaison interne.

```c
static void fonction_privee(void)
{
}
```

Elle ne peut pas être référencée par son nom depuis une autre unité de traduction.

Avec `nm`, elle apparaît généralement sous la forme :

```text
t fonction_privee
```

### 3.2 Fonction publique

Une fonction définie sans `static` possède normalement une liaison externe.

```c
void fonction_publique(void)
{
}
```

Avec `nm` :

```text
T fonction_publique
```

Elle peut être utilisée depuis un autre fichier objet, à condition que sa déclaration soit connue du compilateur et que sa définition soit disponible à l'édition de liens.

### 3.3 Différence fondamentale

```c
static void foo(void);  /* Liaison interne */
void bar(void);         /* Liaison externe */
```

Le mot-clé `static* contrôle*réellement la liaison de*`foo`.

L'absence*de `static` donne normalement à `b*r* une liaison externe.

---

## 4. *e*rôle du mot*clé extern

### 4.1 Déclaration*d'une fonction

En C, les déclar*tions suivantes sont équivalentes *ans le cas habit*el d*une déclaration de fonction publiq*e*:

```c
extern int calculer(int a,*int b);
``*

```c
int calculer(int a, int b);*```

Le*mot-clé `extern` est facultatif.

*l ne rend*pas une fonction davantage exporté*.

### *.2 Déclaration d'une variable glob*le*
Pour les variables, `extern` joue*un*rôle particulièrement important.

*ans `calcul*h` :

```c
extern int compteur*
```

Dans `calcul.c` :

```c
int *ompteur = *;
```

Le fichier d*en-tête déclare la variable.

Le f*chier source*fournit sa définition.

Il faut év*ter*de placer directement dans le fich*er d'en-tête :

*``c
int compteur = *;
```

car chaque*fichier source incluant cet*en-tête pourrait alors fournir une*définition de `*ompteur`, provoquant des erreurs d* déf*nitions multiples à l'édition de l*ens.

*--

## 5. Organisation recommand*e d'une bibliothèque C

*ne bibliothèque devrait*exposer son*interface publique au moyen*d'un ou plusieurs fichiers `.h`.

*xemple :

```text**alcul/
├── include/
│   └── calcul*h
├── src/
│   └*─ calcul.c
*── main*c
```

### 5.1 Interface publique * calcul.h

```c
#ifndef CALCUL_H
#*efine CALCUL_H

int addition(int*a,*int b);
int multiplication(int a, *nt*b);

#endif
```

Ce fichier consti*ue*le contrat public de la bibliothèq*e*

Il indique aux*utilisateurs quelles fonctions ils*peuvent appeler.

Les protections*`#ifndef`,*`#define` et `#endif` évitent les *nclusions multiples*problématiques.

###*5.2 Implémentation : calcul.c

```*
#include "calcul*h"

/* Fonction*privée */
static int verifier(int *)
{
    return x*>= 0;
}

/* Fonction publique */
i*t addition(int a, int*b)
{
*   if (!verifier(a) || *verifier(b))
       *return -1;

    return a + b;
}

/* Fonction publique**/
int multiplication(int a, int b*
{
    return*a * b;
}
```

La fonction `*erifier` est privée*

Les fonctions `addition` et `mul*iplication` constituent l'interfac* publique.

Il est recommandé d'in*lure `calcul*h` dans `calcul.c`.

Cela permet n*tamment*au compilateur de vérifier la cohé*ence des*signatures entre les déclarations *t les déf*nitions.

###*5.3 Utilisation : main.c

```c
#in*lude <stdio*h>
#include "calcul.h"

int main(v*id)
{
   *printf("%d\n", addition(10,*20));
    return 0;
}
```

Compila*ion :

```bash
*cc -Iinclude -c*src/calcul.c -o calcul*o
gcc -Iinclude -c main.c -o main.*
*cc main.o calcul.o -o programme
``*

Exécution :

*``bash
./programme
```

Résultat :*
*``text
30
```

---

## *. Interface publique et visibilité*réelle

*l faut distinguer deux notions*

### 6.1 Interface publique

*lle est définie par les fichiers `**` distribués aux utilisateurs.

Pa**exemple :

```c
/* calcul.h */

in* addition(int*a,*int b);
```

### 6.2 Visibilité ré*lle des symboles*
Elle dépend de la liaison des fon*tions et des*options de compilation et d'éditio* de liens.

Ex*mple :

```c
/* calcul.c */

int a*dition(int a, int b)
{
    return * + b;
*

int fonction_interne(void)
{
   *return 42;
}
```

Même si*`fonction_interne` n'apparaît pas *ans `calcul.h*, elle possède une*liaison externe.

La commande*:

```bash
nm calcul.o
```

aff*chera normalement :

```text
T add*tion
* fonction_interne
```

L*absence d'une déclaration dans le*`.h` ne rend donc*pas une fonction privée.

### 6.3 *onne pratique

*i une fonction est exclusivement u*ilisée dans un fichier*`.c`, il est préférable de la décl*rer `static`.

```c
static*int fonction_interne(void)
{
    r*turn 42;
}
```

*ela permet :

- De limiter sa visi*ilité à l'un*té de traduction.
- D'éviter les c*llisions*de noms entre fichiers objets*
- De rendre explicite*son caractère privé.
- De facilite* certaines optimisations du compil*teur.

---

*# 7. Biblioth*ques statiques (.a)

Une bibliothè*ue statique est une archive conten*nt des fichiers objets*

Création :

```bash
*cc -I*nclude -c src/calcul.c -o calcul.o*ar rcs libcalcul.a calcul.o
```

I*spection :

```bash
nm lib*alcul.a
```

Affichage des symbole* globaux*définis :

```bash
nm -g*--defined-only libcalcul.a
```

Af*ichage des symbol*s indé*inis :

```bash
nm -u libcalcul.a
*``

###*7.1 Signification de U

Exemple :
*```*
extern void foo(void);

void*bar(void)
{
    foo();
}
```

Résu*tat typique :

*``*ext
T bar
U foo
```

Cela*signifie :

- `bar` est définie da*s le fichier objet*
- `*oo` est utilisée mais non définie *ans ce fichier objet*
- L'éditeur de liens devra résoud*e*cette référence.

Un symbole `U` n*est donc pas un symbole exporté.

*'est une référence indéfin*e.

*## 7.2 Édition de liens avec une b*bliothèque*statique

```bash
gcc main.o -L* -lcalcul -o programme
```

L'édit*ur de liens peut extraire les fich*ers objets nécessaires*de `libcalcul.a` pour*résoudre les*références indéfinies.

L'ordre de* arguments peut être important lor* de l'utilisation de bibliothèques*statiques.

---

## *. Bibliothèques partagées (.so)

P*ur une bibliothèque*partagée, il faut distinguer :

- *es symboles présents*dans la bibliothèque.
- Les symbol*s disponibles pour*la liaison dynamique.

*ompilation :

```bash
*cc -fPIC -Iinclude -c src/cal*ul.c -o calcul.o
gcc -shared -o li*calcul.so calcul.o
```

Inspection*des symboles dynamiques :

```bash*nm -* --defined-only libcalcul.so
*``

Cette commande permet d'identi*ier les symboles définis présents *ans la table dynamique.

Pour exam*ner plus précisément leur visibili*é :

```bash
readelf -Ws libcalcul*so
```

### 8.1 Contrôle*explicite de la visibilité

GCC pe*met*de masquer les symboles par défaut*:

*``bash
gcc -fPIC -fvisibility=hidd*n -Iinclude \
   *-c src/calcul.c*-o calcul.o
```

Les fonctions*destinées à être*exportées peuvent alors être annot*es :

```c
__attribute__((visibili*y("default")))
*nt addition(int a,*int b);
```

Une approche plus mai*t*nable consiste à définir*une*macro dans le fichier d'en-tête :
*```c
#ifndef CALCUL_H
#define CALC*L_H

#if*defined(__GNUC__)
#define CALCUL_A*I __attribute__(*visibility("default")))
#else
#def*ne CALCUL_API
#endif*
CALCUL_API int addition(int a, in* b);
CALCUL_API int multiplication*int a, int b);

#endif*```

*ette technique*permet de distinguer explicitement*l'API*publique des symboles internes.

L**visibilité `default` concerne prin*ipalement*l'exportation depuis*les bibliothèques partagées.

Elle*ne rem*lace pas la notion de liaison exte*ne*

---

## 9. Re*ommandations

*##*9.1 Pour les fichiers .*

- Déclarer uniquement les foncti*ns publiques.
- Utiliser des prote*tions contre les inclusions multip*es.
- Document*r les paramètres*et les valeurs de retour.
- É*iter d'exposer les*détails internes*de l'implémentation.
- Incl*re les en-têtes nécessaires aux*types utilisés*dans l'interface*

### 9.2 Pour les*fichiers .c

- Inclure le fichier *.h`*correspondant.
- Déclarer `static`*les fonctions privées*
- Éviter les fonctions globales n*n document*es.
- Conserver les détails d'impl*mentation hors de l'interface publ*que.

### 9.3 Pour les bibliothèqu*s*.a

- Examiner*les symboles avec `nm`.
- Éviter l*s collisions*de noms globaux.
- Lim*ter les symboles globaux aux*fonctions réellement nécessaires l*rsque*c'est possible.

### 9.4 Pour les *ibliothèques .so*
- Contrôler les symboles dyn*miques avec `nm -D`.
- Examiner*leur visibilité avec `readelf`.
- *n*isager `-fvisibility=hidden`.
* Exporter explicitement les foncti*ns de l'API publique*
- Préserver la compatibilité de l*ABI lors des évol*tions.

---

## 10* Synthèse

| Él*ment | Rôle |
|---------|------|
|*`.h` | Déclaration de l'interface *ublique |
| `.c` | Implément*tion*des fonctions |
| `extern* | Déclaration avec liaison extern*,*facultative pour les fonctions ord*n*ires |
| `static` | Liaison intern* pour une*fonction définie au niveau du fich*er*|
| `T` | Symbole global défini*dans `.text` |
| `t` | Symbole loc*l défini dans `.*ext` |
| `U`*| Symbole indéfini |
| `.o`*| Fichier objet |
| `.a` | Archive*de fichiers objets |
| `.so` | Bib*iothèque partagée |
| `nm` |*Inspection des symboles |
| `nm*-D` | Inspection de*la table des symboles dynamiques |*| `read*lf -Ws` | Inspection détaillée des*symboles ELF*|

### Principe essentiel*
Le fichier `.h` définit*l'interface publique par conventio* et*par contrat.

Le mot-clé `static* contrôle*la liaison interne des fonctions.
*Le*mot-clé `extern` ne suffit pas à c*ntrôler*l*exportation des symboles.

Pour un* bibliothèque part*gée, la visibilité des*symboles peut*être contrôlée explicitement avec *es attribut* de visibilité et*les options de compilation.

**Une*bonne bibliothèque*C expose une interface publique mi*imale* stable et documentée, tout en con*ervant ses*détails d'implémentation privés.***

