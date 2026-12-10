# Практическое задание 9. Git

Все действия выполнялись в папке `lab9_git` внутри репозитория с лабораторными работами.
Отчёт — этот файл, скриншоты — в `img/`, номера в именах файлов соответствуют порядку кадров.

## Содержание

1. [Начальная настройка](#начальная-настройка)
2. [Оценка 3: базовые операции](#оценка-3-базовые-операции)
3. [Ветки](#ветки)
4. [Оценка 4: рабочая копия, индекс, HEAD](#оценка-4-рабочая-копия-индекс-head)
5. [Ветки и ff-merge](#ветки-и-ff-merge)
6. [Оценка 5: merge-конфликт в file.txt](#оценка-5-merge-конфликт-в-filetxt)
7. [Оценка 5: merge-конфликт в mergesort.py](#оценка-5-merge-конфликт-в-mergesortpy)
8. [Итог](#итог)

---

## Начальная настройка

Подставил имя и почту, выбрал редактор и завёл алиас для длинной команды лога.

```bash
git config --global user.name "Sharkovsky Denis"
git config --global user.email "<почта>"
git config --global core.editor nano
git config --global alias.lol 'log --oneline --graph --all'
```

`git lol` теперь равносильно `git log --oneline --graph --all` — дальше в отчёте используется именно он.

Репозиторий склонирован с GitHub, внутри создана папка `lab9_git`, в ней — `README.md`. Первый коммит с README:

```bash
git add README.md
git commit -m "docs: add README for lab9"
git push
```

---

## Оценка 3: базовые операции

### 1. Текущая ветка

```bash
git status
```

`On branch master`, рабочее дерево чистое — значит, мы на главной ветке и ничего не потеряно.

![git status — текущая ветка](img/001.png)

### 2. Журнал

```bash
git log --oneline
```

История линейная, в ней только служебные коммиты с README.

![git log --oneline](img/002.png)

### 3. Файл sort.c

Создал `sort.c` и положил туда только функцию сортировки — без `main`, как просят в задании.

![содержимое sort.c](img/003.png)

### 4. status после создания файла

Файл новый, git про него ещё ничего не знает — он в разделе `Untracked files`.

![git status — untracked](img/004.png)

### 5–6. Добавление в индекс

```bash
git add sort.c
git status
```

Файл переехал в `Changes to be committed` — он в области stage, но ещё не в истории.

![git status после add](img/005.png)

### 7. Первый коммит sort.c

```bash
git commit -m "feat: add bubble sort function"
```

### 8. status после коммита

Дерево снова чистое: `nothing to commit, working tree clean`.

![git status — clean](img/006.png)

### 9–12. Комментарий и его индексация

Дописал в файл комментарий, `git status` показал его в `Changes not staged for commit` — изменение есть, но в индекс не попало.

```bash
git add sort.c
git status
```

После `add` тот же файл оказался в `Changes to be committed`.

![git status — изменение в индексе](img/007.png)

### 13–14. Второе изменение и коммит

Правку внёс ещё раз (добавил комментарий про сложность) и закоммитил:

```bash
git commit -m "docs: add complexity comment"
```

### 15. status и log

```bash
git status
git log --oneline -5
```

Дерево чистое, в журнале — новые коммиты поверх служебного.

![git status и git log после коммита](img/008.png)

### 16. Последнее изменение

Ещё один комментарий (про обмен элементов) — проиндексировал и закоммитил:

```bash
git add sort.c   # можно git commit -am, т.к. файл уже отслеживается
git commit -m "docs: add swap comment"
```

![журнал после третьего коммита](img/009.png)

### 17. Пуш

```bash
git push
```

Локальная ветка `master` и `origin/master` встали на один коммит.

![git push](img/010.png)

---

## Ветки

### 1–3. Создание и переключение

```bash
git branch mybranch
git branch
git switch mybranch
```

`git branch` показывает звёздочку у `mybranch` — мы на новой ветке.

![создание ветки mybranch](img/019.png)

### 4–5. status при переключении

Вывод `git status` меняется только первой строкой: `On branch mybranch` вместо `On branch master`. Файлы, коммиты и индекс — те же, потому что ветка только что ответвилась от `master` и указывает на тот же коммит.

![git status в новой ветке](img/020.png)

### 6–7. file1.txt

```bash
echo "Sharkovsky Denis" > file1.txt
git add file1.txt
git commit -m "feat: add file1.txt with name"
```

![ls и cat file1.txt](img/024.png)

Коммит `25be46d` создан в `mybranch`:

![коммит в mybranch](img/026.png)

### 8. Лог ветки

```bash
git log --oneline --graph
```

`mybranch` ушла на один коммит вперёд от `master`.

![log --oneline --graph в mybranch](img/030.png)

### 9–10. Возврат в master

```bash
git switch master
git log --oneline --graph
```

В `master` файла `file1.txt` нет, а в журнале — ни намёка на коммит из `mybranch`: без флага `--all` история чужой ветки не видна.

![переключение на master и лог](img/027.png)

### 11–12. file2.txt и расхождение веток

```bash
echo "second file" > file2.txt
git add file2.txt
git commit -m "feat: add file2.txt in master"
git log --oneline --graph --all
```

Теперь у веток разные коммиты: `master` и `mybranch` разошлись от общей точки.

![две ветки разошлись](img/029.png)

### 13–14. Снова mybranch

```bash
git switch mybranch
ls
```

`file2.txt` в списке отсутствует, хотя физически он лежит в рабочем каталоге — просто в этой ветке его никогда не добавляли. Коммит с ним принадлежит `master`.

![ls на ветке mybranch](img/025.png)

Проверить, что файл есть в `master`:

```bash
git show master:file2.txt
```

### 15. Разница между ветками

```bash
git diff mybranch master
```

Видно ровно то, чем ветки отличаются: `file1.txt` удаляется (он есть только в `mybranch`), `file2.txt` добавляется (он только в `master`).

![git diff mybranch master](img/028.png)

### 16. Документ со скриншотами и пуш ветки

README с результатами добавлен в `mybranch`, закоммичен и отправлен:

```bash
git add README.md img/
git commit -m "docs: level 4 part A report"
git push -u origin mybranch
```

Подтверждение: локальная ветка ушла на GitHub, `origin/mybranch` теперь на том же коммите.

![git push ветки mybranch](img/040.png)

### 17. Две ветки на GitHub

После пуша на удалённом репозитории лежат `master` и `mybranch`. Ветка `master` тоже отправлена:

```bash
git push origin master
```

---

## Оценка 4: рабочая копия, индекс, HEAD

### 1–2. main() в sort.c

```bash
git switch mybranch
```

Файл перезаписан: к функции сортировки добавлен `main`, в котором объявлен массив `int a[] = {4, 2, 0};` и вызвана сортировка.

### 3–4. git diff и git diff --staged

```bash
git diff          # показывает добавленный main()
git diff --staged # пусто
```

Рабочая копия отличается от индекса, а индекс от `HEAD` — нет. Отсюда: `diff` видит правку, `--staged` — нет.

![git diff: видна правка, --staged пуст](img/023.png)

### 5–7. Индексация и повторная проверка

```bash
git add sort.c
git diff          # пусто
git diff --staged # показывает main()
```

После `add` картина зеркальная: рабочая копия совпала с индексом, а индекс разошёлся с последним коммитом.

![после add: --staged показывает main()](img/022.png)

### 8–10. Удаление числа из массива

Убрал из массива число `0`: `int a[] = {4, 2};`

```bash
git diff          # удаление 0
git diff --staged # добавление main()
```

![два diff одновременно](img/021.png)

### 11. Что происходит

В один момент существуют три версии файла:

| Где | Что лежит |
|---|---|
| `HEAD` | `sort.c` только с функцией сортировки и комментариями |
| Индекс (stage) | `sort.c` с добавленным `main()` |
| Рабочая копия | `sort.c` с `main()`, но без числа `0` в массиве |

`git diff` сравнивает **рабочую копию с индексом** — поэтому показывает удаление `0`.
`git diff --staged` сравнивает **индекс с `HEAD`** — поэтому показывает добавление `main()`.

Оба изменения независимы, отсюда и двойственность дальнейшего `status`.

![diff и diff --staged в отчёте](img/037.png)

### 12. sort.c дважды в status

```bash
git status
```

Файл висит одновременно в двух разделах — как изменение, готовое к коммиту, и как незастейдженное. Это прямое следствие шагов 5 и 8.

![sort.c в двух разделах status](img/034.png)

### 13–14. Отмена индексации

```bash
git restore --staged sort.c
git status
```

Файл остался только в `Changes not staged for commit`: индекс вернулся к состоянию `HEAD`, правки никуда не делись — они просто перестали быть подготовленными.

### 15–16. Индексация и коммит

```bash
git add sort.c
git commit -m "feat: add main with array and sort call"
git log --oneline -5
```

Коммит `a723816` — теперь в истории и `main()`, и исправленный массив.

![журнал после коммита main()](img/035.png)

### 17–18. printf и содержимое файла

В `main()` перед `return` добавлена строка:

```c
printf("hello git\n");
```

В файле теперь: функция сортировки, `main` с массивом из двух чисел, вызов сортировки и `printf`.

### 19–20. status и откат файла

```bash
git status        # sort.c изменён, изменение не в индексе
git restore sort.c
```

`git restore` без `--staged` перезаписывает рабочую копию из индекса — то есть возвращает файл к последнему закоммиченному состоянию.

### 21–22. После отката

`printf("hello git\n");` из файла исчез, `git status` снова чистый.

![status и diff после restore](img/038.png)

### 23. Пуш ветки

```bash
git push origin mybranch
```

Ветка `mybranch` с коммитом `a723816` и отчётом отправлена на GitHub.

---

## Ветки и ff-merge

### 1–2. greeting.txt

```bash
touch greeting.txt
git add greeting.txt
git commit -m "Add file greeting.txt"

echo "hello" > greeting.txt
git add greeting.txt
git commit -m "Add content to greeting.txt"
```

Первый коммит `41ca57b` — пустой файл (0 вставок), второй `df41d30` — уже со словом `hello`.

![два коммита с greeting.txt](img/032.png)

### 3–5. Ветка feature/uppercase

```bash
git switch -c feature/uppercase
git status
```

`Switched to a new branch 'feature/uppercase'`, дерево чистое — новая ветка унаследовала всё состояние `master`.

![создание feature/uppercase](img/031.png)

Слэш в имени — общепринятое соглашение: `feature/` как префикс типа работы, `uppercase` — суть изменения.

### 6–7. Правка и коммит

```bash
echo "HELLO" > greeting.txt
git add greeting.txt
git commit -m "feat: uppercase greeting"
```

Коммит `58fa820`.

![правка greeting.txt и коммит](img/050.png)

### 8–9. Ветки и граф

```bash
git branch
git log --oneline --graph --all
```

В списке три ветки — `feature/uppercase` (текущая), `master` и `mybranch`. На графе видно, что `feature/uppercase` ушла вперёд на один коммит.

![git branch и граф](img/049.png)

### 10–12. Возврат в master и сравнение

```bash
git switch master
cat greeting.txt          # hello
git diff master feature/uppercase
```

В `master` по-прежнему строчное `hello`, а `diff` показывает переход `-hello` → `+HELLO`.

![cat и diff веток](img/048.png)

### 13–14. Слияние

```bash
git merge feature/uppercase
cat greeting.txt
```

`Fast-forward df41d30..58fa820` — `master` просто переставил указатель вперёд, потому что с момента ответвления в нём не появилось ни одного своего коммита. Отдельный merge-коммит в такой ситуации не нужен. После слияния в файле `HELLO`.

![fast-forward merge и результат](img/047.png)

### 15. Удаление ветки

```bash
git branch -d feature/uppercase
```

После слияния ветка больше не нужна: её коммит уже достижим из `master`, поэтому `-d` срабатывает без предупреждений.

### 16–17. Слияние mybranch

```bash
git merge mybranch
git log --oneline --graph --all
```

Появился коммит `a27da2b merge: mybranch into master` — здесь слияние не fast-forward, у веток были свои коммиты, поэтому git создал отдельный merge-коммит с двумя родителями.

![граф после слияния mybranch](img/046.png)

### 18–19. Пуш

```bash
git push origin master
```

Ветка `master` вместе с README отправлена на GitHub.

---

## Оценка 5: merge-конфликт в file.txt

### 1–3. Ветка branch1

```bash
git switch master
git pull
git switch -c branch1
echo "This is a relevant fact" > file.txt
git add file.txt
git commit -m "Add relevant fact to file.txt"
```

Коммит `66a099a` в ветке `branch1`.

![создание branch1 и коммит](img/043.png)

### 4–6. Правка в master

```bash
git switch master
echo "This is an indispensable truth!" > file.txt
git add file.txt
git commit -m "Add indispensable truth to file.txt"
git log --oneline --graph --all
```

Коммит `d63293a`. На графе ветки разошлись: у каждой своя версия одного и того же файла.

![расхождение master и branch1](img/042.png)

### 7–8. Слияние и конфликт

```bash
git merge branch1
```

```
CONFLICT (add/add): Merge conflict in lab9_git/file.txt
Automatic merge failed; fix conflicts and then commit the result.
```

`git status` показывает `both added: file.txt` в разделе `Unmerged paths`. Конфликт типа add/add: обе ветки создали файл независимо, общей истории у него нет.

![конфликт и status](img/041.png)

### 9. Разрешение конфликта

Сначала смотрим, что положил git:

```bash
cat file.txt
```

```
<<<<<<< HEAD
This is an indispensable truth!
=======
This is a relevant fact
>>>>>>> branch1
```

![маркеры конфликта в файле](img/054.png)

Открыл `file.txt` в редакторе и убрал маркеры, оставив обе строки:

![файл после исправления](img/053.png)

Затем отметил файл как разрешённый:

```bash
git add file.txt
git commit -m "Merge branch 'branch1' into master, resolve conflict in file.txt"
```

### 10–11. Журнал и пуш

```
[master bdbab2f] Merge branch 'branch1' into master, resolve conflict in file.txt
```

Граф подтверждает, что коммит `bdbab2f` — настоящий merge с двумя родителями: `66a099a` (`branch1`) и `d63293a` (`master`). Работа ветки вошла в `master`.

![merge-коммит branch1 в графе](img/056.png)

```bash
git push origin master
```

---

## Оценка 5: merge-конфликт в mergesort.py

### 1–2. Базовый файл

```bash
git switch master
touch mergesort.py        # содержимое — из base.py
git add mergesort.py
git commit -m "Add base.py content as mergesort.py"
```

Коммит `ec97df3` — заглушка `merge_sort`, которая просто вызывает `m.sort()`.

### 3–5. Ветка Mergesort-Impl

```bash
git switch -c Mergesort-Impl
```

Содержимое `mergesort.py` заменено на код из `righty.py` (две реализации: `merge_sort2` и `merge_sort4`), коммит `d607b9f`.

### 6–7. Версия lefty.py в master

```bash
git switch master
```

Файл заменён на код из `lefty.py` — те же две функции, но с другим порядком разбиения списка (`left/right` наоборот, `last` вместо `fourth`). Коммит `fa7d646`.

### 8–9. Граф и ветки

```bash
git log --oneline --graph --all
git branch
```

Ветки разошлись от `ec97df3`: `master` — в сторону `fa7d646`, `Mergesort-Impl` — в сторону `d607b9f`.

### 10. Слияние и конфликт

```bash
git merge Mergesort-Impl
```

```
CONFLICT (content): Merge conflict in lab9_git/mergesort.py
Automatic merge failed; fix conflicts and then commit the result.
```

`git status` — `both modified: mergesort.py`.

![конфликт в mergesort.py](img/055.png)

Конфликт здесь содержательный: обе версии претендуют на одни и те же функции, и нужно выбрать, какой вариант разбиения оставить. Файл приведён к рабочему виду:

```bash
git add mergesort.py
git commit -m "Merge branch 'Mergesort-Impl' into master, resolve conflict in mergesort.py"
```

```
[master 9233325] Merge branch 'Mergesort-Impl' into master, resolve conflict in mergesort.py
```

![merge-коммит Mergesort-Impl в графе](img/057.png)

### 11. Пуш

```bash
git push origin master
git push origin Mergesort-Impl
```

`master` ушёл (`bdbab2f..9233325`), ветка `Mergesort-Impl` появилась на GitHub как новая (`[new branch]`) — со страницы репозитория GitHub сразу предлагает открыть Pull Request.

![пуш master и Mergesort-Impl](img/051.png)

Проверка после слияния — обе функции сортируют корректно:

```
[1, 1, 3, 4, 5]
[1, 2, 3, 4, 5, 6, 7, 8, 9]
```

![результат работы mergesort.py](img/052.png)

### 12. Документ с результатами

Отчёт дописан и отправлен тем же пушем, что и `master`.

---

## Итог

Итоговая история репозитория:

![итоговый граф](img/057.png)

По графу читаются все этапы работы:

| Коммит | Что это |
|---|---|
| `c66b80d`, `68e454e` | README и функция сортировки (Оценка 3) |
| `338951e`, `ec58f94` | комментарии в `sort.c` |
| `25be46d` | `file1.txt` в ветке `mybranch` |
| `6f9ce5f` | `file2.txt` в `master` — ветки разошлись |
| `41ca57b`, `df41d30` | `greeting.txt` |
| `58fa820` | `HELLO` в `feature/uppercase` |
| `a723816`, `8333ca3` | `main()` в `sort.c` и правка длины массива |
| `a27da2b` | merge `mybranch` в `master` |
| `66a099a` / `d63293a` → `bdbab2f` | конфликт в `file.txt` и его разрешение |
| `ec97df3` → `d607b9f` / `fa7d646` → `9233325` | конфликт в `mergesort.py` и его разрешение |

Что в итоге отработано:

- три области git — рабочая копия, индекс, `HEAD` — и разница между `git diff` и `git diff --staged`;
- `git restore` в двух режимах: откат индекса (`--staged`) и откат файла;
- ветвление, переключение, сравнение веток через `git diff <A> <B>`;
- fast-forward merge и merge с отдельным коммитом;
- два вида конфликтов: add/add на текстовом файле и content на коде;
- разрешение конфликтов вручную и через `git add` + `git commit`, проверка результата по графу.

```

Итоговый граф: обе ветки на месте, `origin/master` и `origin/Mergesort-Impl`
указывают на свои коммиты.

