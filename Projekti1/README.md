# Projekti 1 – Reverse

[LUT CT30A3370, tehtävänanto](https://moodle.lut.fi/mod/page/view.php?id=2132240)

Käännä komennolla `make` tai `gcc -Wall -Werror -o reverse reverse.c`.
Seuraavat esimerkit näyttävät kaikki kolme käyttötapaa.

```sh
printf 'eka\ntoka\n' | ./reverse
printf 'eka\ntoka\n' > rivit.txt
./reverse rivit.txt
./reverse rivit.txt tulos.txt
cat tulos.txt
```

Ohjelma tulostaa ensin rivin toka ja sitten rivin eka. Se lisää joka
rivin loppuun rivinvaihdon. Jokainen getline-funktiolla luettu tekstirivi
lisätään linkitetyn listan alkuun. Koko syötteen täytyy mahtua muistiin.

Ohjelma tarkistaa ennen tulostiedoston avaamista, viittaavatko molemmat
polut samaan tiedostoon. Jos näin on, ohjelma keskeytyy ja syöte säilyy.
Virheissä ohjelma kirjoittaa viestin virhetulosteeseen ja palauttaa arvon 1.
Onnistuneen ajon paluuarvo on 0.

Komento `make test` ajaa 11 testiä väliaikaisessa hakemistossa.
Testien ja ohjeen laatimisessa käytettiin OpenAI Codexia.
