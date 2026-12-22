/* Asciiverse, Windows build: PDCurses prints UTF-8 (PDC_FORCE_UTF8) */
#pragma once
#define CODESET 0
#define nl_langinfo(item) "UTF-8"
