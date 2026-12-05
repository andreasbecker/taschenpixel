# Abenteuer 1: Ulla Unke und das Buch der Gifte

**Thema:** Giftige Tiere und Pflanzen
**Kapitel:** 8 (eins pro Tag)
**Schatz am Ende:** Forscherhut (Accessoire, nur hier erhältlich)
**Status:** alle 8 Kapitel ausgeschrieben, bereit zum Probelesen

## Die Geschichte in einem Satz

Der Wind hat das Forscherbuch von Ulla Unke in alle Richtungen verweht. {name} hilft ihr,
die acht Seiten wiederzufinden, und lernt dabei giftige Tiere und Pflanzen kennen:
zuerst im Garten und im Wald, am Ende reisen die beiden sogar um die Welt.

## Die Botschaft (zieht sich durch alle Kapitel)

- **Anschauen ja, anfassen nein, essen nie**, außer ein Erwachsener sagt, dass es in Ordnung ist.
- Giftige Tiere sind nicht böse. Sie wollen meistens nur in Ruhe gelassen werden.
- Nie Angst machen: In der Geschichte passiert niemandem etwas. Wenn {name} einen Fehler
  machen will, greift Ulla rechtzeitig ein.

## Figuren

- **{name}** (Muhli): eine kleine Kuh, neugierig und ein bisschen verfressen.
  Gibt Hafermilch und hat immer eine Flasche dabei. Liebt australische Gummibärchen.
- **Ulla Unke**: eine Gelbbauchunke mit runder Brille, Forscherin, etwas schusselig.
  Sie ist selbst ein bisschen giftig, darum hat sie einen knallgelben Bauch.
- **Herr Storch**: will Ulla in Kapitel 1 fressen, entschuldigt sich in Kapitel 6
  und fliegt die beiden dann um die Welt
- **Förster Franz** (Kapitel 4): hilft mit dicken Handschuhen
- **Fridolin** (Kapitel 5): ein Feuersalamander, Ullas Cousin

---

## Textformat

Vorschlag für Claude Code, damit wir Geschichten hier im Chat schreiben und direkt
einfügen können.

- `## Kapitel N: Titel` beginnt ein Kapitel.
- `### s1`, `### s2` … sind Seiten. Ohne weitere Angabe geht es mit der nächsten Seite weiter.
- Der Text unter einer Seite ist der Seitentext (1–2 kurze Sätze, max. ca. 54 Zeichen).
- `[bild: id]` zeigt ein Bild auf der Seite (24 × 24 px).
- `wahl:` + `A:` / `C:` gibt eine Entscheidung vor: `A: Text -> s7`.
  Wahl-Texte max. 16 Zeichen, jede Option bekommt eine eigene Zeile unter dem Seitentext.
- `weiter: sX` springt zu einer Seite (um nach einer Abzweigung wieder zusammenzuführen).
- `ende` beendet die Seitenfolge, danach kommt die Frage.
- `### frage`: Fragetext, dann `+ bild` (richtig) und `- bild` (falsch), immer 3 Bilder.
- `### merksatz`: Der Satz kommt ins Forscherbuch (siehe spieldesign.md, 7.2).
- `{name}` wird durch den Namen des Tierchens ersetzt.

**Wichtig:** Das Display ist schwarz-weiß. Im Text dürfen Farben vorkommen
(„knallgelb“), aber Verständnisfragen dürfen nie nur über Farbe lösbar sein.
Die Bilder müssen sich durch ihre Form unterscheiden.

---

## Kapitel 1: Wer bist du denn?

### s1
{name} grast auf der Wiese. Da raschelt es im Gras.
[bild: gras]

### s2
Etwas hüpft heraus. Es sieht aus wie ein Frosch.
[bild: unke]

### s3
„Ich bin kein Frosch!“, quakt es. „Ich bin Ulla.“
[bild: unke]

### s4
Ulla ist Forscherin. Sie trägt eine runde Brille.
[bild: brille]

### s5
Ulla ist traurig. „Der Wind hat mein Buch zerpustet!“
[bild: buch]

### s6
„Alle Seiten sind weg. Hilfst du mir suchen?“
wahl:
A: Sofort helfen -> s7
C: Erst frühstücken -> s7b

### s7
„Hurra!“, ruft Ulla. Sie hüpft vor Freude hoch.
weiter: s8

### s7b
{name} frühstückt schnell ein Büschel Gras. „Jetzt los!“
[bild: gras]
weiter: s8

### s8
Oh nein, ein Storch! Er hat großen Hunger.
[bild: storch]

### s9
Ulla bleibt ganz ruhig. Sie zeigt ihren Bauch.
[bild: unke_bauch]

### s10
Der Bauch ist knallgelb mit schwarzen Flecken.
[bild: unke_bauch]

### s11
Der Storch erschrickt und fliegt schnell weg.
[bild: storch]

### s12
„Gelb und schwarz heißt: Ich bin giftig!“, sagt Ulla.

### s13
„Darum frisst mich keiner. Praktisch, oder?“

### s14
Da! Am Weidezaun liegt etwas. Die erste Seite!
[bild: seite]

### s15
„Morgen suchen wir im Wald weiter“, sagt Ulla.
ende

### frage
Wer wollte Ulla fressen?
+ storch
- katze
- igel

### merksatz
Knallige Farben heißen oft: Achtung, giftig!

---

## Kapitel 2: Der rote Pilz

### s1
Am Morgen gehen {name} und Ulla in den Wald.
[bild: baum]

### s2
Vor dem Wald fließt ein Bach. Wie kommen sie rüber?
[bild: bach]

### s3
Da liegt ein Baumstamm. Und da sind große Steine.
wahl:
A: Über den Stamm -> s4
C: Über die Steine -> s4b

### s4
{name} balanciert über den Stamm. Puh, geschafft!
weiter: s5

### s4b
{name} hüpft von Stein zu Stein. Nur ein Huf wird nass.
weiter: s5

### s5
Im Wald ist es still. Ulla schaut durch ihre Brille.

### s6
„Da!“, ruft sie. „Unter dem Pilz liegt meine Seite!“
[bild: pilz]

### s7
Der Pilz hat einen roten Hut mit weißen Punkten.
[bild: pilz]

### s8
„Der sieht hübsch aus“, sagt {name}. „Ob der schmeckt?“

### s9
„Halt!“, quakt Ulla. „Das ist ein Fliegenpilz.“

### s10
„Er ist giftig. Pilze aus dem Wald isst man nie!“

### s11
„Wie kriegen wir die Seite raus?“, fragt {name}.

### s12
Ulla hat eine Idee. Sie holt einen langen Stock.
[bild: stock]

### s13
Vorsichtig schiebt sie die Seite unter dem Pilz hervor.

### s14
Geschafft! Der Pilz steht noch, und die Seite ist da.
[bild: seite]

### s15
„Zwei Seiten!“, jubelt Ulla. „Morgen geht es weiter.“
ende

### frage
Unter was lag die Seite?
+ pilz
- stein
- baum

### merksatz
Pilze aus dem Wald nie essen!

---

## Kapitel 3: Die falschen Kirschen

### s1
Heute suchen sie am Waldrand. {name} hat großen Hunger.

### s2
An einem Busch hängen glänzende schwarze Beeren.
[bild: beeren]

### s3
„Mmh, Kirschen!“, ruft {name}. Was soll sie tun?
wahl:
A: Beere probieren -> s4
C: Ulla fragen -> s4b

### s4
{name} streckt die Zunge raus. „Stopp!“, ruft Ulla.
weiter: s5

### s4b
„Ulla, darf ich die essen?“ „Gut, dass du fragst!“
weiter: s5

### s5
„Das sind keine Kirschen. Das ist eine Tollkirsche.“
[bild: beeren]

### s6
„Sie sieht lecker aus. Aber sie ist sehr giftig!“

### s7
{name} nickt. „Auf der Weide gibt es auch so was.“

### s8
„Mama sagt: Die gelben Blumen dort fressen wir nicht.“

### s9
„Deine Mama ist klug“, sagt Ulla.

### s10
„Das ist Jakobs-Kreuzkraut. Es ist giftig für Kühe!“

### s11
Da hinten flattert etwas im Wind. Die dritte Seite!
[bild: seite]

### s12
Sie hängt an einem anderen Busch. Der ist harmlos.

### s13
„Drei Seiten!“, jubelt Ulla.

### s14
Zu Hause gibt es Heu. Und ein Gummibärchen!
[bild: gummibaer]
ende

### frage
Was hing an dem Busch?
+ beeren
- pilz
- apfel

### merksatz
Beeren nur essen, wenn ein Erwachsener „Ja“ sagt.

---

## Kapitel 4: Die Riesenpflanze

### s1
Heute weht der Wind sehr stark über die Wiese.

### s2
„Schau, da oben!“, ruft {name}. „Die vierte Seite!“

### s3
Die Seite hängt in einer riesigen Pflanze.
[bild: baerenklau]

### s4
Sie ist größer als ein Erwachsener!

### s5
Oben hat sie weiße Blüten wie große Schirme.
[bild: baerenklau]

### s6
Wie kommt die Seite da runter? Was soll {name} tun?
wahl:
A: Hochklettern -> s7
C: Hilfe holen -> s7b

### s7
{name} will hochklettern. „Nein!“, ruft Ulla.
weiter: s8

### s7b
„Lass uns Hilfe holen“, sagt {name}. „Kluge Idee!“
weiter: s8

### s8
„Das ist Riesen-Bärenklau“, erklärt Ulla.

### s9
„Sein Saft ist gefährlich, wenn die Sonne scheint.“

### s10
„Dann gibt es Blasen auf der Haut. Das tut sehr weh.“

### s11
Da kommt Förster Franz. Er hat dicke Handschuhe an.
[bild: foerster]

### s12
Er trägt auch lange Ärmel und eine lange Hose.

### s13
Vorsichtig holt er die Seite herunter.
[bild: handschuhe]

### s14
„Danke!“, ruft Ulla. {name} schenkt ihm eine Hafermilch.
[bild: hafermilch]

### s15
„Vier Seiten! Die Hälfte haben wir schon!“
ende

### frage
Was trägt Förster Franz an den Händen?
+ handschuhe
- socken
- ringe

### merksatz
Fremde Pflanzen? Finger weg und einen Erwachsenen fragen!

---

## Kapitel 5: Cousin Fridolin

### s1
In der Nacht hat es geregnet. Alles ist nass.
[bild: regen]

### s2
Am Bach sitzt ein schwarzes Tier mit gelben Flecken.
[bild: salamander]

### s3
„Fridolin!“, ruft Ulla. „Das ist mein Cousin.“

### s4
„Ich bin ein Feuersalamander“, sagt Fridolin.
[bild: salamander]

### s5
„Ich komme raus, wenn es geregnet hat. Das mag ich.“

### s6
{name} staunt. „Schwarz und gelb, wie Ullas Bauch!“

### s7
„Genau“, sagt Ulla. „Und was heißt das?“

### s8
„Vorsicht, giftig!“, ruft {name}. „Richtig!“

### s9
Fridolin hat etwas gefunden: die fünfte Seite!
[bild: seite]

### s10
Fridolin sieht ganz weich aus. Was soll {name} tun?
wahl:
A: Streicheln -> s11
C: Nur anschauen -> s11b

### s11
„Lieber nicht“, sagt Fridolin. „Meine Haut ist giftig.“
weiter: s12

### s11b
{name} schaut nur. „Gut gemacht!“, sagt Fridolin.
weiter: s12

### s12
„Wer doch ein Tier anfasst, wäscht danach die Hände.“

### s13
„Mit Seife!“, sagt Ulla. Dann winken sie Fridolin.

### s14
„Tschüss, Fridolin! Jetzt haben wir fünf Seiten!“
ende

### frage
Wann kommt Fridolin heraus?
+ regen
- sonne
- schnee

### merksatz
Nach dem Anfassen von Tieren und Pflanzen: Hände waschen!

---

## Kapitel 6: Picknick mit Besuch

### s1
Heute ist es warm. Ulla und {name} machen ein Picknick.
[bild: korb]

### s2
Es gibt Heu, Fliegen-Kekse und Hafermilch.

### s3
Summ, summ! Eine Wespe landet auf der Flasche.
[bild: wespe]

### s4
Die Wespe krabbelt herum. Was soll {name} tun?
wahl:
A: Wegschlagen -> s5
C: Ruhig bleiben -> s5b

### s5
{name} holt aus. „Nicht hauen!“, ruft Ulla.
weiter: s6

### s5b
{name} bleibt ganz ruhig sitzen. „Sehr gut!“, sagt Ulla.
weiter: s6

### s6
„Im Stachel der Wespe ist ein bisschen Gift.“

### s7
„Sticht dich eine, sag es sofort einem Erwachsenen.“

### s8
Die Wespe nascht ein bisschen. Dann fliegt sie weg.

### s9
Im Picknickkorb liegt etwas. Die sechste Seite!
[bild: seite]

### s10
Plötzlich landet ein großer Vogel. Es ist der Storch!
[bild: storch]

### s11
Ulla zeigt schnell ihren Bauch. Aber der Storch lächelt.

### s12
„Entschuldigung“, sagt er. „Ich fresse dich nicht.“

### s13
„Die letzten Seiten sind übers Meer geflogen.“

### s14
„Steigt auf! Ich bringe euch hin.“
[bild: storch]

### s15
„Fliegen wir nach Australien?“, fragt {name}.

### s16
„Da gibt es die besten Gummibärchen!“
[bild: gummibaer]

### s17
„Erst in den Regenwald“, lacht der Storch.
ende

### frage
Wo lag die Seite?
+ korb
- teller
- flasche

### merksatz
Bei Wespen: ruhig bleiben und nicht hauen.

---

## Kapitel 7: Der goldene Winzling

### s1
Der Storch fliegt lange über das Meer.
[bild: storch]

### s2
Dann landen sie im Regenwald. Es ist heiß und feucht.
[bild: regenwald]

### s3
Überall zwitschert, summt und quakt es.

### s4
„Wo ist die Seite?“, fragt Ulla. Wohin soll {name} gehen?
wahl:
A: Am Fluss lang -> s5
C: Über Lianen -> s5b

### s5
{name} trabt am Fluss entlang. Platsch, ein Fisch!
weiter: s6

### s5b
{name} schwingt an einer Liane. „Juhuuu!“
weiter: s6

### s6
Da! Auf einem Blatt liegt die siebte Seite.
[bild: seite]

### s7
Auf der Seite sitzt ein winziger goldener Frosch.
[bild: pfeilgiftfrosch]

### s8
„Vorsicht!“, flüstert Ulla. „Ein Pfeilgiftfrosch!“

### s9
„Er ist so klein wie eine Streichholzschachtel.“
[bild: pfeilgiftfrosch]

### s10
„Aber er ist einer der giftigsten Frösche der Welt!“

### s11
{name} fragt höflich: „Dürfen wir die Seite haben?“

### s12
Der Frosch quakt leise und hüpft davon.

### s13
Ulla erklärt: „Sein Gift kommt von seinem Essen hier.“

### s14
„Im Zoo frisst er anderes Futter. Da ist er harmlos.“

### s15
„Sieben Seiten! Nur noch eine fehlt.“
ende

### frage
Wo wohnt der goldene Frosch?
+ regenwald
- wueste
- meer

### merksatz
Auch ganz kleine Tiere können sehr giftig sein.

---

## Kapitel 8: Die blauen Ringe

### s1
Der Storch fliegt weiter bis nach Australien.
[bild: storch]

### s2
Sie landen an einem Strand. Das Meer ist ganz klar.
[bild: meer]

### s3
„Wo sind die Gummibärchen?“, fragt {name}. Ulla lacht.

### s4
„Erst die Seite!“ Da, in einer Muschel steckt sie!
[bild: muschel]

### s5
Daneben sitzt ein Krake, nicht größer als ein Golfball.
[bild: krake]

### s6
{name} geht näher. Plötzlich leuchten blaue Ringe auf!
[bild: krake]

### s7
„Ein Blaugeringelter Krake!“, flüstert Ulla.

### s8
„Die Ringe heißen: Komm mir nicht zu nah!“

### s9
„Er ist sehr giftig.“ Was soll {name} tun?
wahl:
A: Seite schnappen -> s10
C: Warten -> s10b

### s10
„Warte!“, ruft Ulla. „Wenn wir ihn ärgern, beißt er.“
weiter: s11

### s10b
{name} wartet ganz geduldig. „Prima!“, flüstert Ulla.
weiter: s11

### s11
Nach einer Weile schwimmt der Krake davon.

### s12
Die Ringe werden blass. Er wollte nur seine Ruhe.

### s13
{name} holt die Seite aus der Muschel. Acht Seiten!
[bild: seite]

### s14
Ulla klebt alle Seiten ein. Das Buch ist wieder ganz!
[bild: buch]

### s15
Am Strand ist ein Kiosk. Dort gibt es …

### s16
… australische Gummibärchen! {name} strahlt.
[bild: gummibaer]

### s17
{name} teilt mit allen. Dazu gibt es Hafermilch.
[bild: hafermilch]

### s18
Dann fliegt der Storch alle nach Hause.
[bild: storch]

### s19
Ulla setzt {name} ihren Forscherhut auf.
[bild: hut]

### s20
„Du bist jetzt eine echte Gift-Forscherin!“
ende

### frage
Was bekommt {name} am Ende?
+ hut
- krone
- brille

### merksatz
Giftige Tiere wollen meistens nur ihre Ruhe.

---

## Benötigte Bilder (24 × 24 px)

Zum Selbermalen, ✓ = kommt auch woanders vor (Essen, Accessoires).

| Kapitel | Bilder |
|---|---|
| 1 | gras, unke, unke_bauch, brille ✓, buch, storch, seite, katze, igel |
| 2 | baum, bach, pilz, stock, stein |
| 3 | beeren, gummibaer ✓, apfel ✓ |
| 4 | baerenklau, foerster, handschuhe, hafermilch ✓, socken, ringe |
| 5 | regen, salamander, sonne, schnee |
| 6 | korb, wespe, teller, flasche |
| 7 | regenwald, pfeilgiftfrosch, wueste, meer |
| 8 | muschel, krake, hut ✓, krone ✓ |

## Faktencheck (für Erwachsene)

- Gelbbauchunke: lebt in Deutschland, oben unscheinbar, Bauch gelb mit dunklen Flecken.
  Bei Gefahr zeigt sie ihn („Unkenreflex“). Ihr Hautsekret ist giftig bzw. reizend.
- Fliegenpilz: giftig. Tollkirsche: Beeren sehr giftig, besonders für Kinder.
- Riesen-Bärenklau: Der Saft verursacht zusammen mit Sonnenlicht verbrennungsartige Blasen.
- Feuersalamander: Hautgift, aktiv bei feuchtem Wetter. Nach dem Anfassen Hände waschen.
- Wespe: Gift im Stachel. Bei Allergie gefährlich, deshalb immer einem Erwachsenen sagen.
- Pfeilgiftfrosch: Der Schreckliche Pfeilgiftfrosch (goldgelb) wird ca. 5 cm groß.
  Gift stammt aus der Nahrung, Tiere aus Zucht/Zoo sind ungiftig.
- Blaugeringelter Krake: Körper etwa golfballgroß, sehr giftig, zeigt bei Gefahr leuchtend
  blaue Ringe, beißt nur, wenn er bedrängt wird.
- Jakobs-Kreuzkraut: giftig für Rinder und Pferde. Frisch auf der Weide meiden sie es meist
  wegen des bitteren Geschmacks, gefährlich wird es vor allem im Heu.
