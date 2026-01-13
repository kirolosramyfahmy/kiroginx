# Kiroginx

Un serveur web HTTP/1.1 haute performance écrit en **C99 strict**. 
Conçu pour la robustesse et la rapidité sans aucune dépendance externe.

## Points Clés
- **Performance** : Architecture thread-pool non bloquante.
- **Fiabilité** : Gestion mémoire stricte (0 fuites vérifiées avec Valgrind).
- **Simplicité** : Code pur sans librairie tierce, uniquement POSIX.
- **Benchmarks** : 38k+ requêtes/seconde sur M3 (10k requêtes, 100 concurrents).

## Démarrage Rapide

### Compiler
```bash
make
```

### Lancer
```bash
./kiroginx 8080
```

### Tester
```bash
./test.sh
```

## Vérification Docker
```bash
docker build -t kiroginx-test .
docker run -it kiroginx-test ./test.sh
```
