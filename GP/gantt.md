```mermaid
gantt
    dateFormat DD-MM-YYYY
    title Gantt MiShell (Projet Système Groupe 25)
    excludes 19-12-2025, 20-12-2025, 21-12-2025, 22-12-2025, 23-12-2025, 24-12-2025, 25-12-2025, 26-12-2025, 27-12-2025, 28-12-2025, 29-12-2025, 30-12-2025, 31-12-2025, 01-01-2026, 02-01-2026, 03-01-2026, 04-01-2026
    section Projet principal
        BoucleDébut :        des1, 18-11-2025, 3w
        Parser :        des2, 18-11-2025, 3w
        FuncB :         des3, 18-11-2025, 3w
        Tests :         des4, 20-11-2025, 3w
        FuncC :         des7, 21-11-2025, 3w
        Tests FuncC :         des8, 22-11-2025, 3w

        BoucleFin :     des5, after des4, 2w
        Tests Boucle:         des6, after des4, 2w

        

        Mise En Forme : des9, after des6, 4d
        Scénario : des10, after des9, 1d
        Post-Mortem : milestone, des11, after des10, 1d


    section Documentation/Outils
        Doc Parser : des13, 18-11-2025, 2w
        Doc FuncB : des14, 18-11-2025, 1w
        Doc FuncC : des18, 21-11-2025, 2w

        Makefile : des19, 20-11-2025, 5d
        CI/CD (pipeline) : des20, 20-11-2025, 5d

        
```