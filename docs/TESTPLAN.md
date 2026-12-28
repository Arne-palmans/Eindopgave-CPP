# Testplan

De automatische tests draaien met `ctest` (zie de README). `rules` test de spelregels en de
console, `gui` klikt op de echte knoppen van het venster.

## Automatische tests

| Onderdeel | Wat wordt gecontroleerd | Verwacht resultaat | Bestand |
|---|---|---|---|
| HP | Genezen, schade en negatieve waarden | HP blijft tussen 0 en 100 | `CombatTests.cpp` |
| Polymorfisme | Dezelfde aanval van 10 op Kobold en draak | 10 en 5 schade | `CombatTests.cpp` |
| Kritieke treffer | d20 geeft 20 | Dubbele schade | `CombatTests.cpp` |
| Kopie van de kerker | Monster in de kopie krijgt schade | Origineel blijft gelijk | `CombatTests.cpp` |
| Orakel | Beginner tegenover held met Flame Tongue | Betere held, hogere kans | `CombatTests.cpp` |
| RingBuffer | Meer elementen dan plaatsen, kopie, foute index | Oudste verdwijnt, kopie staat los, exception | `ContainerTests.cpp` |
| Spelverloop | Winnen, sterven, ontsnappen met worp 7 en 8 | 7 mislukt, 8 lukt | `GameSessionTests.cpp` |
| Handelaar | Te weinig goud, geen verbetering, onbekend wapen, volle buidel | Aankoop geweigerd, goud blijft | `GameSessionTests.cpp` |
| Foute save | Onmogelijke kamer, HP, goud, drankjes of wapen | `SaveError` | `GameSessionTests.cpp` |
| Bestand | Opslaan en laden, geen of beschadigd bestand | Zelfde spel terug, of `SaveError` | `SaveAndConsoleTests.cpp` |
| Foute keuze | `-1` typen in een gevecht | "Invalid choice.", gevecht gaat verder | `SaveAndConsoleTests.cpp` |
| Console | Tekst in plaats van een getal, volledig spel | Geen crash, winst of verlies | `SaveAndConsoleTests.cpp` |
| Venster | Nieuw spel, winst, verlies, winkel, volgend monster | Juiste pagina en knoppen | `GuiTests.cpp` |
| Thread | 20 aanvragen na elkaar en afsluiten tijdens het rekenen | Laatste antwoord klopt, geen crash | `GuiTests.cpp` |

## Handmatige tests

| Stap | Verwacht |
|---|---|
| Start het spel en ga de kerker binnen | Het valhek gaat omhoog en de camera loopt naar de Kobold |
| Val aan | Het zwaard zwaait, de Kobold licht op en het schadegetal stijgt op |
| Koop een Flame Tongue | Het zwaard in beeld wordt vurig oranje |
| Kijk naar het orakel voor en na die aankoop | De winstkans stijgt |
| Laat de draak aanvallen | Hij spuwt vuur en het beeld licht rood op |
| Sla op, sluit het venster, start opnieuw en kies Continue | Naam, HP, goud, wapen en kamer zijn hetzelfde |
| Sluit het venster midden in een gevecht | Het programma stopt zonder foutmelding |
