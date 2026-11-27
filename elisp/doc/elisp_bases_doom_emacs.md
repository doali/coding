# Elisp pour utilisateur Doom Emacs

# 1. Introduction

Emacs Lisp (Elisp) est le langage de programmation utilisé pour étendre et personnaliser Emacs. Contrairement à de nombreux éditeurs, une grande partie d'Emacs est elle-même écrite en Elisp.

Doom Emacs repose fortement sur cette capacité de personnalisation.

---

# 2. Architecture générale

## Interpréteur Elisp

Le code Elisp est :

- lu (Read)
- évalué (Eval)
- affiché (Print)

Ce cycle est appelé REPL.

```text
Texte source
    |
    v
 Reader
    |
    v
 Objet Lisp
    |
    v
  Eval
    |
    v
 Résultat
    |
    v
 Print
```

## REPL

Dans Emacs :

```elisp
(+ 1 2)
```

Résultat :

```elisp
3
```

Commandes utiles :

- `M-:` : eval-expression
- `ielm` : REPL interactif
- `eval-buffer`
- `eval-region`
- `eval-defun`

---

# 3. Syntaxe Lisp

## Préfixée

```elisp
(+ 1 2)
(* 2 3)
```

Au lieu de :

```c
1 + 2
```

## S-expressions

```elisp
(+ (* 2 3) 5)
```

---

# 4. Listes

```elisp
'(1 2 3)
```

ou

```elisp
(list 1 2 3)
```

Accès :

```elisp
(car '(1 2 3))
; => 1

(cdr '(1 2 3))
; => (2 3)
```

---

# 5. Atomes

Principaux types :

```elisp
42
3.14
"texte"
'a
nil
t
```

---

# 6. Symboles

Les symboles sont fondamentaux.

```elisp
(setq x 42)
```

Ici :

- `x` est un symbole
- sa valeur est `42`

Inspection :

```elisp
(symbol-name 'x)
(symbol-value 'x)
```

Propriétés :

```elisp
(put 'x 'description "compteur")
(get 'x 'description)
```

---

# 7. Variables

## Globales

```elisp
(setq compteur 0)
```

## Locales

```elisp
(let ((x 1)
      (y 2))
  (+ x y))
```

## Constantes

```elisp
(defconst pi 3.14159)
```

## Variables configurables

```elisp
(defcustom mon-option t
  "Description.")
```

---

# 8. Fonctions

## Définition

```elisp
(defun carre (x)
  (* x x))
```

## Appel

```elisp
(carre 4)
```

---

# 9. Fonctions de première classe

Une fonction peut être manipulée comme une valeur.

```elisp
(setq f #'carre)
(funcall f 5)
```

Passage en paramètre :

```elisp
(mapcar #'carre '(1 2 3))
```

---

# 10. Fonctions d'ordre supérieur

Fonction recevant ou renvoyant une fonction.

```elisp
(defun appliquer (f x)
  (funcall f x))
```

Utilisation :

```elisp
(appliquer #'1+ 10)
```

---

# 11. Lambda

```elisp
(lambda (x)
  (* x x))
```

Usage :

```elisp
(mapcar
 (lambda (x)
   (* x x))
 '(1 2 3))
```

---

# 12. Closures

Une closure capture son environnement.

```elisp
(defun make-counter ()
  (let ((n 0))
    (lambda ()
      (setq n (1+ n)))))
```

```elisp
(setq c (make-counter))
(funcall c)
(funcall c)
```

La valeur de `n` est conservée.

---

# 13. Passage par valeur / référence

Elisp transmet les références aux objets.

## Entier

```elisp
(setq x 10)
```

L'entier est immutable.

## Liste

```elisp
(setq l '(1 2 3))
```

Une fonction peut modifier la structure référencée.

```elisp
(setcar l 99)
```

Résultat :

```elisp
(99 2 3)
```

On parle souvent de passage de référence d'objet.

---

# 14. Conditions

```elisp
(if condition
    vrai
  faux)
```

Exemple :

```elisp
(if (> x 10)
    "grand"
  "petit")
```

---

# 15. Conditionnel multiple

```elisp
(cond
 ((< x 0) "negatif")
 ((= x 0) "zero")
 (t "positif"))
```

---

# 16. Boucles

## while

```elisp
(while (< i 10)
  (setq i (1+ i)))
```

## dolist

```elisp
(dolist (x '(1 2 3))
  (message "%s" x))
```

## dotimes

```elisp
(dotimes (i 10)
  (message "%s" i))
```

---

# 17. Gestion des erreurs

```elisp
(condition-case err
    (/ 1 0)
  (error
   (message "%s" err)))
```

---

# 18. Structures de données

## Listes

```elisp
'(1 2 3)
```

## Vecteurs

```elisp
[1 2 3]
```

## Hash table

```elisp
(make-hash-table)
```

---

# 19. Entrées / Sorties

## Lecture utilisateur

```elisp
(read-string "Nom : ")
```

```elisp
(read-number "Age : ")
```

## Affichage

```elisp
(message "Bonjour")
```

---

# 20. Manipulation de fichiers

## Lire un fichier

```elisp
(with-temp-buffer
  (insert-file-contents "test.txt")
  (buffer-string))
```

## Écrire un fichier

```elisp
(with-temp-file "test.txt"
  (insert "Bonjour"))
```

## Tester l'existence

```elisp
(file-exists-p "test.txt")
```

---

# 21. Buffers

Un buffer représente un texte en mémoire.

## Buffer courant

```elisp
(current-buffer)
```

## Changer de buffer

```elisp
(switch-to-buffer "*scratch*")
```

## Créer un buffer

```elisp
(get-buffer-create "*demo*")
```

## Exécuter dans un buffer

```elisp
(with-current-buffer "*demo*"
  (insert "hello"))
```

---

# 22. Fenêtres (Windows)

Une window est une vue sur un buffer.

```text
Frame
 +----------------+
 | Window 1       |
 +----------------+
 | Window 2       |
 +----------------+
```

## Split

```elisp
(split-window-right)
(split-window-below)
```

## Window courante

```elisp
(selected-window)
```

---

# 23. Frames

Une frame est une fenêtre graphique de l'OS.

```elisp
(selected-frame)
```

Créer une frame :

```elisp
(make-frame)
```

---

# 24. Processus externes

```elisp
(shell-command "ls")
```

Capture :

```elisp
(shell-command-to-string "hostname")
```

---

# 25. Programmation concurrente

Elisp n'est pas conçu comme Go ou Erlang.

Mécanismes disponibles :

- processus asynchrones
- timers
- threads (Emacs 26+)

## Timer

```elisp
(run-at-time 5 nil
             (lambda ()
               (message "hello")))
```

## Thread

```elisp
(make-thread
 (lambda ()
   (message "travail")))
```

Attention : les threads partagent l'environnement Emacs.

---

# 26. Macros

Une macro génère du code.

```elisp
(defmacro twice (expr)
  `(progn ,expr ,expr))
```

Utilisation :

```elisp
(twice (message "hello"))
```

---

# 27. Packages

Installation :

```elisp
(package-install 'magit)
```

Avec Doom :

```elisp
(package! mon-package)
```

---

# 28. Hooks

Très utilisés dans Doom.

```elisp
(add-hook 'c++-mode-hook
          #'display-line-numbers-mode)
```

---

# 29. Conseils (Advice)

Intercepter une fonction.

```elisp
(advice-add
 #'find-file
 :before
 (lambda (&rest _)
   (message "avant")))
```

---

# 30. Debug

## Trace

```elisp
(message "%s" variable)
```

## Debugger

```elisp
(toggle-debug-on-error)
```

## Profilage

```elisp
(profiler-start 'cpu)
(profiler-report)
```

---

# 31. Doom Emacs : fichiers importants

```text
~/.doom.d/
├── init.el
├── config.el
└── packages.el
```

## init.el

Activation des modules.

## packages.el

Déclaration des packages.

## config.el

Configuration personnelle.

---

# 32. Workflow recommandé

Pour apprendre Elisp sous Doom Emacs :

1. Utiliser `M-:`.
2. Tester dans `*scratch*`.
3. Utiliser `ielm`.
4. Lire l'aide avec `C-h f` et `C-h v`.
5. Évaluer les fonctions avec `eval-defun`.
6. Lire le code source des packages.

---

# 33. Aide mémoire rapide

```elisp
setq       ; affectation
let        ; portée locale
if         ; condition
cond       ; multi condition
defun      ; fonction
lambda     ; fonction anonyme
defmacro   ; macro
message    ; affichage
mapcar     ; transformation liste
funcall    ; appel indirect
apply      ; appel avec liste d'arguments
with-current-buffer
save-excursion
condition-case
```
