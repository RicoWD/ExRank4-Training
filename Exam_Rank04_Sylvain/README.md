

```bash
cc microshell.c -o microshell
./microshell /bin/ls "|" /usr/bin/grep microshell ";" /bin/echo i love my microshell
```

```bash
chmod +x test1.sh
./test1.sh
```

```bash
chmod +x test2.sh
./test2.sh
```

#### Points clés à mémoriser

1. **Un seul descripteur “entrée” vivant** : `in_fd` circule d’une commande à l’autre ; toujours le fermer dès qu’il n’est plus utile.
2. **Pipe facultatif** : créé uniquement si la commande courante alimente la suivante (`need_pipe`).
3. **Redirections minimales** :

   * Entrée du fils ← `in_fd`.
   * Sortie du fils → `pipe_write` seulement lorsqu’un pipe est requis.
4. **Attente des enfants** : appeler `waitpid(-1, …)` régulièrement pour éviter les zombies ; dans cette version, on attend juste après chaque fork.
5. **Built-in unique (`cd`) traité dans le père** : jamais dans le fils, jamais autour d’un pipe.
6. **Gestion d’erreurs** :

   * Toute erreur système (hors `execve` et `chdir`) ⇒ message « fatal » + `exit(1)`.
   * Échec `execve` ⇒ message « cannot execute <path> ».
   * Mauvais `cd` ⇒ message spécifique.
7. **Limite de 30 fichiers** respectée en fermant systématiquement :

   * Les extrémités de pipe inutiles dans le père et le fils.
   * L’ancien `in_fd` dès qu’il est remplacé.

---

Avec ces blocs mentaux, on peut reconstituer ou expliquer le microshell sans se souvenir du code exact, tout en garantissant la conformité aux contraintes d’examen.
