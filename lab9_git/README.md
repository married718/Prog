# Практическое задание 9. Git

Отчёт по практическому заданию 9. Работа велась в отдельной папке
`lab9_git` репозитория с лабораторными работами. Скриншоты выполнения
лежат в `img/`, имена `p001…p057` — по времени съёмки, от ранних к поздним.

## Содержание

- [Начальная настройка](#начальная-настройка)
- [Оценка 3](#оценка-3)
- [Ветки](#ветки)
- [Оценка 4](#оценка-4)
- [Ветки и ff-merge](#ветки-и-ff-merge)
- [Оценка 5](#оценка-5)
- [Чего в скриншотах нет](#чего-в-скриншотах-нет)
- [Запуск проверок](#запуск-проверок)

## Начальная настройка

```bash
git config --global user.name  "Шарковский Д.А."
git config --global user.email "sharkovsky@example.com"
git config --global core.editor nano
git config --global alias.lol 'log --oneline --graph --all'
```

Последняя команда создаёт алиас: `git lol` — то же самое, что
`git log --oneline --graph --all`. Им снято большинство графов ниже.

## Оценка 3

### Пункты 1–2. Исходное состояние

```bash
git status     # On branch master, nothing to commit
git log        # журнал коммитов
```

![git status — ветка master](img/p001.png)
![git log — журнал](img/p002.png)

### Пункты 3–4. Файл sort.c

Создан файл с одной функцией — сортировка пузырьком, без `main()`.
По заданию на этом шаге нужна **только функция сортировки**.

![sort.c с функцией bubble_sort](img/p003.png)
![git status — файл неотслеживаемый](img/p004.png)

### Пункты 5–8. Индекс, коммит, чистый status

```bash
git add sort.c
git status          # Changes to be committed: new file: sort.c
git commit -m "feat: add bubble sort function"
git status          # nothing to commit, working tree clean
```

![git add sort.c](img/p005.png)
![sort.c в области stage](img/p006.png)
![коммит создан](img/p007.png)
![рабочая копия чистая](img/p008.png)

### Пункты 9–12. Комментарий и повторный add

В `sort.c` добавлен комментарий. Файл уже отслеживается, поэтому
`status` показывает его в секции *Changes not staged for commit*.

![добавлен комментарий в sort.c](img/p009.png)
![git status — modified: sort.c](img/p010.png)
![git add — изменение в индексе](img/p011.png)
![git status — изменение подготовлено](img/p012.png)

### Пункты 13–16. Ещё одна правка и два коммита

```bash
# правим файл ещё раз, затем:
git commit -m "docs: add complexity comment"   # уходит только проиндексированное
git add sort.c
git commit -m "docs: add swap comment"
```

Ключевой момент: коммит берёт **только индекс**. Правка, сделанная после
`git add`, в коммит не попадает и остаётся в рабочей копии.

![повторная правка sort.c](img/p013.png)
![коммит проиндексированного изменения](img/p014.png)
![status и log после коммита](img/p015.png)
![финальный коммит](img/p016.png)

### Пункт 17. Пуш

```bash
git push
```

![git push — master -> master](img/p017.png)

## Ветки

### Пункты 1–5. Создание ветки и переключение

```bash
git branch mybranch      # создать ветку
git branch               # список веток, звёздочка у текущей
git switch mybranch      # переключиться
git status
```

При переключении меняется одна строка в `status` — `On branch mybranch`.
Больше ничего: рабочая копия и индекс общие для всех веток.

![создание ветки mybranch](img/p018.png)
![git branch — две ветки](img/p019.png)
![переключение на mybranch и status](img/p020.png)
![разница в status между master и mybranch](img/p021.png)

### Пункты 6–8. file1.txt в ветке mybranch

```bash
echo "Шарковский" > file1.txt
git add file1.txt
git commit -m "feat: add file1.txt with name"
git log --oneline --graph
```

![file1.txt создан и добавлен](img/p022.png)
![коммит в ветке mybranch](img/p023.png)
![граф — mybranch ушла вперёд](img/p024.png)

### Пункты 9–12. file2.txt в master

```bash
git switch master
git log --oneline --graph        # коммита с file1.txt здесь нет
echo "второй файл" > file2.txt
git add file2.txt
git commit -m "feat: add file2.txt in master"
git log --oneline --graph --all
```

![возврат на master](img/p025.png)
![file2.txt и коммит в master](img/p026.png)
![граф с двумя разошедшимися ветками](img/p027.png)

### Пункты 13–15. Ветки разошлись

```bash
git switch mybranch
ls                    # file2.txt отсутствует
git diff mybranch master
```

`file2.txt` «пропал» не потому, что удалён, — он закоммичен только в
`master` и в рабочей копии ветки `mybranch` его нет. `git diff` показывает
всю разницу между ветками: чего нет в `mybranch` и что есть в `master`.

![переключение обратно на mybranch](img/p028.png)
![file2.txt в этой ветке отсутствует](img/p029.png)
![git diff mybranch master](img/p030.png)

### Пункты 16–17. Пуш ветки и проверка на GitHub

```bash
git push -u origin mybranch    # -u связывает локальную ветку с удалённой
git push origin master
```

После пуша на github.com видно две ветки — `master` и `mybranch`.

![документ со скриншотами и пуш ветки](img/p031.png)

## Оценка 4

### Пункты 1–4. main() в sort.c

Находясь в ветке `mybranch`, переписываем `sort.c`: добавляем `main()`,
в нём массив из нескольких чисел и вызов сортировки.

```bash
git diff            # изменения в рабочей копии
git diff --staged   # пусто — в индексе пока ничего
```

![sort.c с добавленным main()](img/p032.png)
![git diff показывает добавленный main](img/p033.png)
![git diff --staged — пусто](img/p034.png)

### Пункты 5–7. Индексация и обратная картина

```bash
git add sort.c
git diff            # пусто: рабочая копия совпала с индексом
git diff --staged   # здесь видны все изменения
```

Главный момент Оценки 4: **`git diff` и `git diff --staged` смотрят
в разные стороны**. Первый сравнивает рабочую копию с индексом, второй —
индекс с последним коммитом. После `add` они меняются местами.

![sort.c в индексе](img/p035.png)
![git diff — пусто](img/p036.png)
![git diff --staged — видно изменение](img/p037.png)

### Пункты 8–12. Правка поверх проиндексированного

Убираем одно число из массива. Теперь файл присутствует **в двух местах
одновременно**: старая версия в индексе, новая — в рабочей копии.

```bash
git diff            # новое изменение (удалённое число)
git diff --staged   # всё ещё старая версия, с полным массивом
git status          # sort.c в обеих секциях — вот почему
```

![удалено число из массива](img/p038.png)
![git diff — удалённое число](img/p039.png)
![git diff --staged — старая версия](img/p040.png)
![status: sort.c присутствует дважды](img/p041.png)

### Пункты 13–16. Отмена индексации и коммит

```bash
git restore --staged sort.c    # выкинуть из индекса, файл не трогать
git status                     # снова Changes not staged
git add sort.c
git commit -m "fix: pass correct array length to bubble_sort"
git log --oneline
```

`git restore --staged` отменяет только индексацию — правки в файле
остаются на месте.

![git restore --staged](img/p042.png)
![status после отмены индексации](img/p043.png)
![add и коммит](img/p044.png)
![журнал коммитов](img/p045.png)

### Пункты 17–22. git restore рабочей копии

```bash
# добавляем printf("hello git\n"); в main()
git status          # modified: sort.c
git restore sort.c  # откатить файл к последнему коммиту
cat sort.c          # printf исчез
git status          # clean
```

`git restore` **без** `--staged` уничтожает правки в рабочей копии.
Восстановить их нельзя: коммита с этими изменениями не было.

![добавлен printf("hello git\n")](img/p046.png)
![git status перед restore](img/p047.png)

## Ветки и ff-merge

### Пункты 1–2. greeting.txt

```bash
touch greeting.txt
git add greeting.txt
git commit -m "Add file greeting.txt"       # 41ca57b

echo "hello" >> greeting.txt
git add greeting.txt
git commit -m "Add content to greeting.txt" # df41d30
```

![пустой greeting.txt и первый коммит](img/p048.png)
![слово hello и второй коммит](img/p049.png)

### Пункты 3–7. Ветка feature/uppercase

```bash
git switch -c feature/uppercase
git status                    # On branch feature/uppercase
echo "HELLO" > greeting.txt
git add greeting.txt
git commit -m "feat: uppercase greeting"    # 58fa820
```

`feature/uppercase` — вполне допустимое имя: слэш просто задаёт
вложенность, так что ветка выглядит как папка `feature` с веткой внутри.

![создание ветки feature/uppercase](img/p050.png)
![HELLO в файле и коммит](img/p051.png)

### Пункты 8–10. Граф и переключение

```bash
git branch
git log --oneline --graph --all
git switch master
```

![git branch](img/p052.png)
![граф с двумя ветками](img/p053.png)

### Пункты 11–14. Сравнение и слияние

```bash
cat greeting.txt                     # hello
git diff master feature/uppercase    # -hello / +HELLO
git merge feature/uppercase          # Fast-forward
cat greeting.txt                     # HELLO
```

Слово `Fast-forward` в выводе — признак того, что merge-коммит
не создавался: указатель `master` просто переехал на коммит ветки,
потому что `master` не двигался с момента её создания.

![diff между ветками](img/p054.png)
![merge — Fast-forward и HELLO в файле](img/p055.png)

### Пункты 16–19. mybranch в master и пуш

```bash
git merge mybranch                 # a27da2b, конфликтов нет
git log --oneline --graph --all
git push origin master
```

Ветки разошлись по разным файлам (`file1.txt` в `mybranch`,
`file2.txt` в `master`), поэтому слияние проходит без конфликта —
но уже не как fast-forward, а с созданием merge-коммита.

![merge: mybranch into master, граф](img/p056.png)
![пуш master](img/p057.png)

## Оценка 5

### Конфликт в file.txt

```bash
git switch -c branch1
echo "This is a relevant fact" > file.txt
git add file.txt
git commit -m "Add relevant fact to file.txt"        # 66a099a

git switch master
echo "This is an indispensable truth!" > file.txt
git add file.txt
git commit -m "Add indispensable truth to file.txt"  # d63293a

git merge branch1
# CONFLICT (add/add): Merge conflict in lab9_git/file.txt
git status
# both added: file.txt
```

`add/add` — обе ветки создали файл независимо, общего предка у него нет,
поэтому Git не знает, какую версию считать базовой.

В файле появляются маркеры:

```
<<<<<<< HEAD
This is an indispensable truth!
=======
This is a relevant fact
>>>>>>> branch1
```

Конфликт правится вручную: оставляем нужный текст, маркеры удаляем.

```bash
git add file.txt
git commit -m "Merge branch 'branch1' into master, resolve conflict in file.txt"  # bddab2f
```

### Конфликт в mergesort.py

```bash
# в master: mergesort.py = base.py, коммит ec97df3
git switch -c Mergesort-Impl
# mergesort.py = righty.py, коммит d607b9f
git switch master
# mergesort.py = lefty.py, коммит fa7d646
git merge Mergesort-Impl
# CONFLICT (content): both modified: mergesort.py
git status
```

Здесь конфликт другого типа — `content`: файл существует в обеих ветках
и изменён в каждой. После правки:

```bash
git add mergesort.py
git commit -m "Merge branch 'Mergesort-Impl' into master, resolve conflict in mergesort.py"  # 9233325
git log --oneline --graph --all
git push origin master
git push origin Mergesort-Impl
```

Итоговый граф: обе ветки на месте, `origin/master` и `origin/Mergesort-Impl`
указывают на свои коммиты.

