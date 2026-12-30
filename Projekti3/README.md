# Projekti 3 – Unix Shell

[LUT CT30A3370, tehtävänanto](https://moodle.lut.fi/mod/page/view.php?id=2132242)
· [OSTEP, Unix Shell](https://github.com/remzi-arpacidusseau/ostep-projects/tree/master/processes-shell)

## Kääntäminen ja käyttö

Linuxilla tai macOS:llä tarvitaan C-kääntäjä ja POSIX-rajapinnat.
Aja tässä kansiossa `make` tai `gcc -Wall -Werror -o wish wish.c`.
Käynnistä komennolla `./wish` ja kirjoita esimerkiksi seuraavat rivit.
Esimerkki korvaa tiedostot eka ja toka nykyisessä hakemistossa.

```text
echo yksi kaksi>eka&echo kolme>toka
cat eka toka
path /bin /usr/bin
cd /
pwd
exit
```

Ensimmäisen rivin kaksi komentoa toimivat rinnakkain. Seuraava rivi
tulostaa tiedostot järjestyksessä, ensin "yksi kaksi" ja sitten "kolme".
Viimeinen ulkoinen komento tulostaa juurihakemiston polun.

Eräajossa anna tiedostonimi käynnistysargumenttina. Esimerkiksi

```sh
printf 'echo alku\necho loppu\n' > ajo.txt
./wish ajo.txt
```

## Toteutus

- Ilman argumentteja ohjelma tulostaa kehotteen `wish> ` ja lukee
  vakiosyötettä. Eräajossa kehote jää pois. getline varaa riville tilaa
  tarpeen mukaan. Syötteen loppu ja kelvollinen exit palauttavat arvon 0.
- Merkki & erottaa komennot. Tyhjät osat ohitetaan. Välilyönnit ja
  sarkaimet erottavat argumentit. Merkit & ja > toimivat myös ilman välejä.
  Lainausmerkeille, putkille ja muuttujien laajennukselle ei ole erityistukea.
- Sisäiset komennot suoritetaan heti pääprosessissa vasemmalta oikealle.
  cd tarvitsee yhden hakemiston, exit ei ota argumentteja. path korvaa
  hakulistan, jonka alkuarvo on /bin. Pelkkä path tyhjentää listan.
  Jo käynnistyneiden lasten hakemisto ja hakulista säilyvät ennallaan.
- fork luo lapsen jokaiselle ulkoiselle komennolle. Lapsi etsii ohjelmaa
  hakemistojärjestyksessä käyttäen access-kutsua ja käynnistää sen
  execv-kutsulla. Pääprosessi odottaa wait-kutsulla kaikki rivin lapset
  ennen seuraavaa riviä. Samalle näytölle tulostavien lasten järjestys voi vaihdella.
- Yksi > ja yksi tiedostonimi ohjaavat ulkoisen ohjelman molemmat
  tulosteet samaan tiedostoon. open tyhjentää aiemman sisällön ja dup2
  vaihtaa tiedostokuvaajat vain lapsessa. Sisäiset komennot sivuuttavat
  syntaksiltaan kelvollisen uudelleenohjauksen.
- Virheet menevät virhetulosteeseen. Esimerkiksi puuttuva komento antaa
  viestin `Command not found` ja väärä ohjaus `Invalid redirection`.
  Käsittely jatkuu komentovirheen jälkeen. Virheellinen käynnistys tai
  lukukelvoton eräajotiedosto palauttaa arvon 1. Tehtävänannon yhteisen
  virheviestin saa komennolla `WISH_STANDARD_ERRORS=1 ./wish ajo.txt`.
  Ulkoiset ohjelmat tuottavat omat virheviestinsä.

## Testaus

`make test` ajaa Python 3:lla 18 testiä väliaikaisissa hakemistoissa.
Rinnakkaisuustestissä cat odottaa nimetystä putkesta syötettä, jonka
saman rivin echo kirjoittaa. Peräkkäinen toteutus jäisi odottamaan ja
ylittäisi aikarajan. Seuraava rivi tarkistaa tulostiedostojen sisällön.
`make clean` poistaa käännetyn ohjelman.

Toteutuksessa, testauksessa ja dokumentoinnissa käytettiin OpenAI Codexia.
