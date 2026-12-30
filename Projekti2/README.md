# Projekti 2 – Unix Utilities

[LUT CT30A3370, tehtävänanto](https://moodle.lut.fi/mod/page/view.php?id=2132241)
· [OSTEP, Unix Utilities](https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/initial-utilities)

## Kääntäminen ja kokeilu

Suorita tässä hakemistossa Linuxilla tai macOS:llä. Komento `make` kääntää
kaikki ohjelmat. Yksittäisen ohjelman voi kääntää esimerkiksi komennolla
`gcc -o my-cat my-cat.c -Wall -Werror`.

```sh
make
printf 'kissa\nKissa\nmerikissa\n' > sanat.txt
./my-cat sanat.txt
./my-grep kissa sanat.txt
printf 'kissa\nkoira\n' | ./my-grep kissa
printf 'aaa' > alku.txt
printf 'aabb' > loppu.txt
./my-zip alku.txt loppu.txt > sarjat.z
od -An -tx1 sarjat.z
./my-unzip sarjat.z > purettu.txt
cat alku.txt loppu.txt | cmp - purettu.txt && echo OK
make test
```

## Toiminta

- **my-cat** kopioi tiedostot annetussa järjestyksessä 8192 tavun lohkoina.
  Se säilyttää rivinvaihdot sellaisinaan. Ilman argumentteja se lopettaa heti.
- **my-grep** hakee tekstiriveiltä kirjaimellista osamerkkijonoa kirjainkoko
  huomioiden. Esimerkissä sekä kissa että merikissa täsmäävät. Tyhjä haku
  valitsee kaikki rivit. Ilman tiedostonimiä syöte luetaan vakiosyötteestä.
  getline kasvattaa rivipuskuria tarpeen mukaan.
- **my-zip** yhdistää tiedostot yhdeksi tavuvirraksi ja laskee peräkkäiset
  samat tavut. Jokainen sarja vie viisi tavua, joista neljä ensimmäistä
  sisältää toistomäärän koneen omassa tavujärjestyksessä ja viimeinen
  toistettavan tavun. Yli INT32_MAX tavun sarja jaetaan osiin.
  Esimerkissä kolme ja kaksi a-kirjainta yhdistyvät yhdeksi viiden sarjaksi.
  Lyhyillä sarjoilla tiedosto voi kasvaa. Muoto on RLE, eikä se ole yhteensopiva
  tavallisten ZIP-arkistojen kanssa.
- **my-unzip** purkaa yhden tai useamman RLE-tiedoston vakiotulosteeseen.
  Tiedostonimet ja tiedostorajat eivät tallennu. Vajaa tietue tai
  ei-positiivinen määrä keskeyttää purkamisen.

Onnistuminen palauttaa arvon 0 ja virhe arvon 1. Myös tulokseton haku onnistuu.
Ohjelmat lopettavat ensimmäiseen avausvirheeseen. Pakkaus ja purku ohjaavat
avausvirheet virhetulosteeseen, jotta viesti ei sekoitu binääridataan.

## Testaus

`make test` vaatii Python 3:n. Testit vertaavat tulosteita tavuittain ja
tarkistavat paluuarvot. Mukana on pitkä rivi, tyhjiä tiedostoja, virheellisiä
syötteitä, tiedostorajojen yli jatkuva sarja ja kaikkien 256 tavuarvon
pakkaus ja purku. `make clean` poistaa käännetyt ohjelmat.

Koodin, testien ja dokumentaation laadinnassa käytettiin OpenAI Codexia.
