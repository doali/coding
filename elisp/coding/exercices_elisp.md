# Exercices et corrections Elisp

## Exemple corrigé : calcul de taille récursif

```elisp
(setq l-a '(1 2 3 4 5))

(message "%d" (car l-a))
(message "%S" (cdr l-a))

(defun taille (l a)
  (if (null l)
      a
    (taille (cdr l) (1+ a))))

(taille l-a 0)

(defun afficher-taille (l)
  (message "%S => %d" l (taille l 0)))

(afficher-taille l-a)
```

Résultat :

```text
(1 2 3 4 5) => 5
```

## Version idiomatique

```elisp
(defun taille (l)
  (if (null l)
      0
    (1+ (taille (cdr l)))))
```

## Fonction native Emacs

```elisp
(length '(1 2 3 4 5))
```
