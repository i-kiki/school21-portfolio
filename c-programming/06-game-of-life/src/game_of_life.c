#include <ncurses.h>
#include <stdio.h>

#define STROKI 25
#define STOLBZY 80

char poluchi_simvol_ruzhja(int i, int j) {
  const int ruzhje[36][2] = {
      {5, 1},  {5, 2},  {6, 1},  {6, 2},  {5, 11}, {6, 11}, {7, 11}, {4, 12},
      {8, 12}, {3, 13}, {9, 13}, {3, 14}, {9, 14}, {6, 15}, {4, 16}, {8, 16},
      {5, 17}, {6, 17}, {7, 17}, {6, 18}, {3, 21}, {4, 21}, {5, 21}, {3, 22},
      {4, 22}, {5, 22}, {2, 23}, {6, 23}, {1, 25}, {2, 25}, {6, 25}, {7, 25},
      {3, 35}, {4, 35}, {3, 36}, {4, 36}};
  int zhiva = 0;
  for (int k = 0; k < 36 && !zhiva; k++) {
    if (ruzhje[k][0] == i && ruzhje[k][1] == j) {
      zhiva = 1;
    }
  }
  return zhiva ? '*' : ' ';
}

char poluchi_simvol_pulsara(int i, int j) {
  int dr = i - 12;
  if (dr < 0)
    dr = -dr;
  int dc = j - 40;
  if (dc < 0)
    dc = -dc;
  int zhiva = 0;
  if ((dr == 1 || dr == 6) && (dc >= 2 && dc <= 4))
    zhiva = 1;
  if ((dc == 1 || dc == 6) && (dr >= 2 && dr <= 4))
    zhiva = 1;
  return zhiva ? '*' : ' ';
}

char poluchi_simvol_kletki(int i, int j, int tip) {
  char simvol = ' ';
  if (tip == 1 && ((i == 0 && j == 1) || (i == 1 && j == 2) ||
                   (i == 2 && (j >= 0 && j <= 2))))
    simvol = '*';
  if (tip == 2 &&
      ((i == 12 && (j >= 39 && j <= 41)) || (i == 13 && (j >= 38 && j <= 40))))
    simvol = '*';
  if (tip == 3 && (i == 12 && (j >= 39 && j <= 41)))
    simvol = '*';
  if (tip == 4 &&
      ((i == 10 && (j == 10 || j == 11)) || (i == 11 && (j == 10 || j == 11)) ||
       (i == 12 && (j == 12 || j == 13)) || (i == 13 && (j == 12 || j == 13))))
    simvol = '*';
  if (tip == 5 &&
      ((i == 10 && (j == 11 || j == 14)) || (i == 11 && j == 10) ||
       (i == 12 && (j == 10 || j == 14)) || (i == 13 && (j >= 10 && j <= 13))))
    simvol = '*';
  if (tip == 6)
    simvol = poluchi_simvol_ruzhja(i, j);
  if (tip == 7)
    simvol = poluchi_simvol_pulsara(i, j);
  return simvol;
}

void zapishi_fayl(const char *imya_fayla, int tip) {
  FILE *fayl = fopen(imya_fayla, "w");
  if (fayl) {
    for (int i = 0; i < STROKI; i++) {
      for (int j = 0; j < STOLBZY; j++) {
        fputc(poluchi_simvol_kletki(i, j, tip), fayl);
      }
      fputc('\n', fayl);
    }
    fclose(fayl);
  }
}

void sozdaj_fajly_esli_nuzhno(int *sozdano) {
  *sozdano = 0;
  FILE *proverka = fopen("init7.txt", "r");
  if (proverka) {
    fclose(proverka);
  } else {
    zapishi_fayl("init1.txt", 1);
    zapishi_fayl("init2.txt", 2);
    zapishi_fayl("init3.txt", 3);
    zapishi_fayl("init4.txt", 4);
    zapishi_fayl("init5.txt", 5);
    zapishi_fayl("init6.txt", 6);
    zapishi_fayl("init7.txt", 7);
    *sozdano = 1;
  }
}

int vvod_polya(int pole[STROKI][STOLBZY]) {
  int oshibka = 0;
  for (int i = 0; i < STROKI && !oshibka; i++) {
    for (int j = 0; j < STOLBZY && !oshibka;) {
      int simvol = getchar();
      if (simvol == EOF) {
        oshibka = 1;
      } else if (simvol == '*' || simvol == ' ') {
        pole[i][j] = (simvol == '*') ? 1 : 0;
        j++;
      }
    }
  }
  return !oshibka;
}

int poschitay_sosedey(int pole[STROKI][STOLBZY], int str, int stlb) {
  int summa = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (!(i == 0 && j == 0)) {
        int stroka = (str + i + STROKI) % STROKI;
        int stolbec = (stlb + j + STOLBZY) % STOLBZY;
        summa += pole[stroka][stolbec];
      }
    }
  }
  return summa;
}

void sleduyushee_pokolenie(int pole[STROKI][STOLBZY],
                           int sled_pole[STROKI][STOLBZY]) {
  for (int i = 0; i < STROKI; i++) {
    for (int j = 0; j < STOLBZY; j++) {
      int kol_vo = poschitay_sosedey(pole, i, j);
      int zhivaya = pole[i][j];
      sled_pole[i][j] = 0;
      if (zhivaya && (kol_vo == 2 || kol_vo == 3)) {
        sled_pole[i][j] = 1;
      } else if (!zhivaya && kol_vo == 3) {
        sled_pole[i][j] = 1;
      }
    }
  }
}

void kopiruj_pole(int pole[STROKI][STOLBZY], int sled_pole[STROKI][STOLBZY]) {
  for (int i = 0; i < STROKI; i++) {
    for (int j = 0; j < STOLBZY; j++) {
      pole[i][j] = sled_pole[i][j];
    }
  }
}

void pokazhi_pole(const int pole[STROKI][STOLBZY]) {
  clear();
  for (int i = 0; i < STROKI; i++) {
    for (int j = 0; j < STOLBZY; j++) {
      if (pole[i][j] == 1) {
        mvaddch(i, j, '*');
      } else {
        mvaddch(i, j, ' ');
      }
    }
  }
  refresh();
}

void igrovoy_cikl(int pole[STROKI][STOLBZY]) {
  int sled_p[STROKI][STOLBZY];
  int zaderzhka = 100;
  int igra_idet = 1;

  initscr();
  noecho();
  cbreak();
  curs_set(0);

  while (igra_idet) {
    pokazhi_pole(pole);
    timeout(zaderzhka);
    int simvol = getch();

    if (simvol == ' ') {
      igra_idet = 0;
    } else if (simvol == 'a' || simvol == 'A') {
      if (zaderzhka > 10)
        zaderzhka -= 10;
    } else if (simvol == 'z' || simvol == 'Z') {
      if (zaderzhka < 1000)
        zaderzhka += 10;
    }

    if (igra_idet) {
      sleduyushee_pokolenie(pole, sled_p);
      kopiruj_pole(pole, sled_p);
    }
  }
  endwin();
}

int main(void) {
  int pole[STROKI][STOLBZY];
  int sozdano = 0;

  sozdaj_fajly_esli_nuzhno(&sozdano);

  if (sozdano) {
    printf(
        "Файлы инициализации (init1.txt - init7.txt) были успешно созданы!\n");
    printf("Теперь запустите игру: ./game_of_life < init6.txt\n");
  } else {
    if (vvod_polya(pole)) {
      if (freopen("/dev/tty", "r", stdin) != NULL) {
        igrovoy_cikl(pole);
      } else {
        printf("Ошибка: не удалось перенаправить ввод на терминал.\n");
      }
    } else {
      printf("Ошибка ввода. Ожидалось поле 80x25 из * и пробелов.\n");
    }
  }

  return 0;
}