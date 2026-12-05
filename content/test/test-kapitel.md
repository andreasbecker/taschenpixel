# Test: {name} probiert das Lesen aus

Kurzes Test-Kapitel für die Lese-Engine (Eltern-Menü → „Lesetest“).
Es kommt im Buch-Menü nicht vor. Format wie in content/abenteuer/01-giftige-tiere.md.

## Kapitel 1: Ein Test für {name}

### s1
Hallo {kind}! Hier kannst du lesen. Drück A, dann geht es weiter.
[bild: unke]

### s2
Mit C geht es eine Seite zurück. Probier es ruhig aus!

### s3
Diese Seite ist extra lang. Sie passt nicht auf einen Bildschirm. Darum geht sie auf dem nächsten weiter.
[bild: unke]

### s4
Jetzt darfst du entscheiden. Was soll {name} machen?
wahl:
A: Gras fressen -> s5
C: Schlafen -> s5b

### s5
{name} frisst Gras. Mampf, mampf, lecker!
weiter: s6

### s5b
{name} schläft ein bisschen. Chrrr, chrrr …
weiter: s6

### s6
Das war der Test. Toll gelesen!
ende

### frage
Wer hat dir „Hallo“ gesagt?
+ unke
- fehlt
- fehlt

### merksatz
Lesen macht schlau.
