* Пример простого фильтра для ffmpeg *

myinvert - принимает один параметр strength - от 0 до 100

Пример использования 
```
ffmpeg -i input.mp4 -vf "myinvert=strength=80" -c copy output.mp4
```

Установка.

1. Скопируйте файл vf_myinvert.c в папку libavfilter в исходниках ffmpeg
2. Добавьте в файл allfilters.c строку 
```
extern const FFFilter ff_vf_myinvert;
```
4. В папке libavfilter в файл Makefile добавьте строку 
```
OBJS-$(CONFIG_MYINVERT_FILTER) += vf_myinvert.o
```

5. В вызов configure для сборки FFmpeg добавьте

  --enable-filter=myinvert \


6. Пересоберите ffmpeg и установите его.

7. Проверьте наличие фильтра

```
ffmpeg -filters | grep myinvert
```

Использование:

Параметр фильтр strength регулирует степень инверсии . 0 - оригинальный цвет, 100 - полная инверсия

```
./ffmpeg -i test.mp4 -vf myinvert=strength=100 output.mp4
```








