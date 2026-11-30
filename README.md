# Complex-Calculator

Un calculator în linie de comandă scris de la zero în C++ modern. Evaluează **exact** expresii cu numere întregi oricât de mari, fracții și numere complexe, fără erorile de rotunjire ale virgulei mobile.

```
> (1/3 + 1/6) * 4
= 2
> 0xFF + 0b1010 - 0o17
= 250
> (3+4i)*(1-2i)
= 11-2i
> (2+3i)/(1-i)
= -1/2+5/2i
> (1+i)^8 + 17%5
= 18
> (-27/8)^(1/3)
= -3/2
> 1.5 + 0.25
= 7/4
> 123456789012345678901234567890*987654321098765432109876543210
= 121932631137021795226185032733622923332237463801111263526900
```

## Funcționalități

- **Numere întregi de dimensiune arbitrară**, prin clasa proprie `BigInt`, limitate doar de memoria disponibilă
- **Aritmetică rațională exactă:** orice număr e păstrat ca fracție ireductibilă, așa că `1/3 + 1/6` dă exact `1/2`, iar `0.1` e chiar `1/10`
- **Numere complexe** cu părți raționale, scrise cu sufixul `i` (`3+4i`, `2i`, `i`)
- **Operatori:** `+`, `-`, `*`, `/`, `%`, `^`, plus și minus unar și paranteze, cu precedența și asociativitatea corecte (`2^3^2` = `2^9`)
- **Puteri exacte:** exponenți întregi pentru orice număr (`(1+i)^4` = `-4`, `2^-2` = `1/4`) și exponenți raționali pentru numere reale, când rezultatul e rațional (`(-27/8)^(1/3)` = `-3/2`); rezultatele iraționale, ca `2^(1/2)`, sunt raportate ca neimplementate
- **Restul împărțirii:** `%` pentru numere întregi (cu semnul deîmpărțitului, ca în C++: `-7%3` = `-1`) și pentru întregi Gaussieni (câtul rotunjit la cel mai apropiat întreg Gaussian: `(7+2i)%(2+3i)` = `-2i`)
- **Înmulțire implicită:** `2(3+4)`, `(1+2)(3+4)`
- **Literali în mai multe baze:** zecimal (inclusiv cu zecimale, `3.25`), hexazecimal (`0x`), octal (`0o`) și binar (`0b`)
- **Erori raportate clar:** împărțirea la zero, caracterele necunoscute și expresiile invalide (de exemplu `2 3`, fără operator) sunt semnalate, iar programul nu se oprește

## Cum funcționează

### `BigInt`
- Reprezentare semn-modul, cu cifre în baza 2³² (`uint32_t`) stocate în ordine de la cea mai puțin semnificativă la cea mai semnificativă
- **Înmulțire Karatsuba**, în O(n^1.585) în loc de O(n²); sub un prag mic se folosește înmulțirea clasică
- **Împărțire prin Algoritmul D al lui Knuth** (TAOCP vol. 2), cu normalizarea divizorului și estimarea câtului
- Operatori de deplasare pe biți și citire din șir de caractere: în baza 10 prin înmulțiri și adunări repetate, iar în bazele 2, 8 și 16 direct pe biți

### `rational`
- Numărător și numitor `BigInt`, simplificate prin cmmdc după fiecare operație, cu semnul păstrat la numărător
- Construcție exactă din șiruri zecimale (`"3.25"` devine `13/4`)

### `complex<T>`
- Șablon (template) generic, constrâns de conceptul `este_numeric`, folosit aici cu `T = rational`
- Punct de personalizare `try_exact_divide`, găsit prin ADL, pentru împărțirea exactă pe orice tip numeric

### Analizorul de expresii
1. **Împărțirea în atomi:** împarte expresia în numere, operatori și paranteze. Deosebește minusul unar de cel binar, recunoaște prefixele de bază și sufixul `i` și inserează automat `*` la înmulțirea implicită.
2. **Algoritmul „shunting-yard” al lui Dijkstra:** transformă expresia în formă postfixată (notație poloneză inversă), respectând precedența și operatorii asociativi la dreapta.
3. **Evaluare:** calculează forma postfixată cu o stivă. Valorile sunt păstrate direct ca `complex<rational>` în atomi, fără conversii repetate prin șiruri de caractere.

## Compilare

Necesită CMake 3.25+ și un compilator cu suport pentru C++26 (proiectul a fost dezvoltat cu Clang, în CLion).

```bash
git clone git@github.com:Victor-depanatorul/Complex-Calculator.git
cd Complex-Calculator
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/Complex-Calculator
```

La pornire, programul rulează un set de teste (fiecare compară rezultatul afișat cu cel așteptat), apoi intră în modul interactiv. Introdu o expresie pe linie; o linie goală închide programul.

## Planuri

- [x] Operatorul `^`
- [x] Operatorul `%` pentru numere întregi și întregi Gaussieni
- [ ] Clasă `BigFloat` (mantisă `BigInt` și exponent binar) pentru rezultate iraționale, de exemplu `2^(1/2)`
- [ ] Funcții matematice (`sqrt`, `sin`, `log`, ...)
