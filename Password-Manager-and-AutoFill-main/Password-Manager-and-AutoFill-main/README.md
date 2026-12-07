Timpul estimat de implementare: 6 ore

Problema 1:
Aceasta primește ca date de intrare un text și o cheie. Dacă 
vreuna din acestea conține caractere care nu sunt litere, 
afișează "INVALID".
Dacă datele de intrare sunt valide, prelungește cheia prin repetare
până la lungimea textului prin funcția extindereCheie.
Criptează textul, în funcție de 2 cazuri, făcând apel la codul
ASCII:
- dacă caracterul este majusculă, text[i] - 'A' reprezintă
poziția literei în intervalul 0-25, +26 pentru că în alfabetul extins
majusculele sunt după minuscule, +distanta(cheie[i]) reprezintă numărul 
de poziții cu care deplasăm la dreapta litera(=distanța literei
corespunzătoare din cheie față de 'a' în aflabetul extins)
- pentru minuscule este același procedeu, fără +26 deoarece alfabetul
începe cu litere mici

Problema 2:
Programul citește n perechi(cuvânt, înlocuire) și un text, pe care
le memorează dinamic. Pentru fiecare pereche, caută aparițiile 
cuvântului în text folosind strstr. La fiecare apariție găsită,
verifică prin funcția este_cuvant dacă este un cuvânt întreg
(delimitat de semne de punctuație sau începutul/sfârșitul 
textului). Dacă da, construiește în aux un nou șir
în care cuvintele sunt înlocuite cu valoarea asociată, realocând
memoria. Apoi textul vechi e înlocuit cu aux, până se parcurg
toate aparițiile fiecărui cuvânt și se eliberează memoria.

Problema 3:
Programul generează un șir aleator de caractere ASCII folosind
un seed și o lungime citite de la tastatură. Pentru fiecare caracter
din șir,în funcția transformare_șir, alege aleator o 
metoda de codificare dintre cele 3 funcții
(codificare 1, 2 și 3). Rezultatele codificărilor sunt
concatenate într-un șir final, care este afișat la sfărșit.