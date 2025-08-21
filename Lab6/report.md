# Search Engine - Dawid Zawiślak

## 1) Dane

Zbiór danych skada się w całości z artykułów **Wikipedii** w języku angielskim. 
<br><br>
Pobrane zostało ok. 65 000 artykółów za pomocą web crawlera.
<br>
Punktem startowym był artykuł: https://en.wikipedia.org/wiki/Computer_science
<br><br>
Kod web crawlera znajduję się w pliku `server/web_crawler.py`. W pliku konfiguracyjnym `server/config.py` można ustawić m.in. ilość artykułów do pobrania oraz ścieżkę do katalogu gdzie będą zapisywane.

## 2) Obróbka danych

Dane są przetwarzane w kilku etapach:

<ol type="A">
  <li><b>Splitting</b><br>
  Pierwszym etapem jest podział artukułów na tablicę słów używanych później do konstrukcji słowników.<br>
  Dokonuję tego dzieląc słowa po wszystkich znakach nie będących literą, cyfrą lub znakiem ']' (poniżej wyjaśnienie).
  </li><br>
  <li><b>Stemming</b>
  Następnie za pomocą <i>PorterStemmer</i>a z modułu <b>nltk</b> ucinam końcówki wyrazów aby nie rozróżniać różnych form słów.
  </li><br>
  <li><b>Usuwanie Stop Words i przypisów</b>
  Artykóły z <b>Wikipedii</b> posiadają wiele przypisów postacii [1] dlatego aby się ich pozbyć z wynikowego zbioru słów zdecydowałem się na nie rozdzielanie słów po znaku ']' i teraz poprostu odfiltrowywuje słowa które kończą się tym znakiem. Ponadto korzystam z listy angielskich <i>Stop Words</i> z modułu <b>nltk</b>, które stemmuje a nasępnie odfiltrowywuję te słowa z mojego słownika.
  </li>
</ol>

## 3) Tworzenie słowników

Kolejnym etapem jest utworzenie słowników.<br>
Ze słów pozostałych i obrobionych w poprzednim etapie tworzone są różne słowniki.

### 1. Słowniki artykółów
Zawierają one wszystkie słowa z danego artykułu z licznością ich występowania.

### 2. Słownik globalny (dictionary.pkl)
Zawiera on podaną w pliku konfiguracyjnym liczbę najczęściej występujących słów we wszystkich artykułach lącznie.

### 3. Częstość występowania w plikach (word_usage.pkl)
Zawiera te same klucze co słownik globalny, a wartości to ilość plików w ilu występuje dane słowo.

___
### Procesy opisane w 2) i 3) punktach są realizowane w skrypcie `server/process_articles.py`, a opcje konfiguracji dostępne w `server/config.py`. Pliki słowników zapisywane są na dysku.

## 4) Tworzenie BagOfWords
BagOfWords przechowuje jako macierz rzadką korzystając z `csr_matrix` z modułu <b>scipy.sparse</b>.

Kolejne kolumny macierzy odpowiadają osobnym artykułom, tworzone są one w następujący sposób.
<br>
Kolejne wiersze odpowiadają słowom ze słownika globalnego, a wartości w nich to:

`count_in_article * log(cnt_of_articles/cnt_of_file_where_word_is_present)`

Dzięki takiej formule ograniczamy "ważność" słów które są wspólne dla dużej liczby artykułów.

Następnie każdą kolumne normalizujemy aby wielkość artykółów nie wpływała na moc słów.

Macierz BagOfWords zapisywana jest w pliku `A.pkl`.

Ten krok realizowany jest za pomocą skryptu `server/create_bags_of_words.py` i standardowo w pliku konfiguracyjnym możliwe jest dostosowanie.

## Klasa SearchEngine i low rank approximation

W pliku `server/search_engine.py` znajduje się klasa SearchEngine. Która inicjalizuje wyszukiwarke i udostępnia metode do robienia zapytań.
<br>
Kolejno wczytuje ona BagOfWords, nazwy artykułów, oraz słownik z licznościami występowań plików.
<br>
Następnie liczy, lub wczytuję z dysku macierze dekompozycji SVD dla k = 100, 1 000, 5 000, 10 000, oraz wczytuje lub liczy normy ich kolumn używane póżniej do normalizacji wyników zapytań.

### Metoda query
Pozwala ona na wykonywanie zapytań w naszej wyszukiwarce. Przyjmuję ona treść zapytania, ilość najbardziej dopasowanych wyników do zwrócenia i parametry dotyczące opcjonalnej low rank approximation BagOfWords. 

Wewnątrz metody tworzony jest wektor `q` na takiej samej zasadzie jak kolumna w macierzy BagOfWords z treści zapytania.

Następnie liczona jest miara cosinusowa pomiędzy zapytaniem a każdym artykułem. Dla naszych znormalizowanych danych sprowadza się to do dzialania `qA` kolejne wartości w wynikowym wektorze to dopasowania w mierze cosinusowej [0-1] danego artykułu do wektora zapytań. 
<br><br>
Metoda zwraca dopasowania, tytuły artykułów i linki do rządanej liczby najlepiej dopasowanych artykułów.
<br><br>
Korzystając z low rank approximation formuła wygląda następująco `qUDV/svd_norm`, gdzie svd_norm to długości kolejnych kolumn w macierzy UDV. Wartość obliczana jest "w biegu", ze względu na ograniczenia związane z ilością pamięci RAM. 

# Aplikacja do obsługi wyszukiwarki

## 1) Serwer

Pobiera w zapytaniu parametry zapytania i zwraca wyniki wyszukiwania, zaimplementowany jest w pliku `server/server.py`, korzystając z modułu Flask. <br>
Udostępnia on endpoint w postaci `localhost/query/<q>/<cnt>/<svd>/<k>`, gdzie q - treść zapytania, cnt - ilość wyników do zwrócenia, svd - 0/1 flaga czy używać aproksymacji, k - parametr do aproksymacji.
<br>

## 2) Aplikacja kliencka 

Aplikacja z GUI napisana w React.js pozwalająca na wykonywanie zapytań i wyświetlanie wyników.
<br>
Znajduję się ona w folderze `app` i można ją uruchomić za pomocą komendy `npm run dev`.

### Przykładowe wyszukiwanie:

<img src="./demo.png" alt="" />

### Subiektywne wnioski dotyczące użycia `low rank approximation` na macierzy BagOfWords:

Dla poziomów k = 100 i 1000 czasami można zauważyć "lepsze zrozumienie" zapytania. Dla k = 100 pojawia się dużo szumu i wyniki czasami mogą wydawać się bardziej losowe. Np. dla zapytania przedstawionego na zdjęciu powyżej aproksymacja z k = 100 zwróciła ogólnie niżej dopasowane wyniki i dużo algorytmów związanych z MST, ale zwróciła również więcej algorytmów dotyczących szukania najkrótszej ścieżki w grafie niż opcja bez aproksymacji. 
<br><br>
Wyższe wyniki k rzędu 5000 i 10000 zwracają wyniki raczej zbliżone do opcji bez aproksymacji.
<br>
<b>Uwaga! Zapytania mogą się liczyć dłużej (do kilkunastu, kilkudziedzieciu sekund) ze względu na obliczanie macierzy UDV częsciowo w miejscu przy wykonywaniu zapytania (przyczyną jest opisane wyżej ograniczenie związane z ilością pamięci RAM na mojej maszynie).</b>