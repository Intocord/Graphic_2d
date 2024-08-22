//
// Created on 2024/8/16.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef COMMON_LOG_DRAW_H
#define COMMON_LOG_DRAW_H

#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_text_blob.h>

const size_t bufferSize = 1000;
const size_t fontSize = 16;
#define DRAWING_DRAW_TEXT_BLOB(canvas, x, y, ...)                                                           \
    do {                                                                                                    \
        char* buf = new char[bufferSize];                                                                   \
        sprintf(buf, __VA_ARGS__);                                                                          \
        if (ret == 0) {                                                                                     \
            return;                                                                                         \
        }                                                                                                   \
        OH_Drawing_Font* font = OH_Drawing_FontCreate();                                                    \
        OH_Drawing_FontSetTextSize(font, fontSize);                                                         \
        OH_Drawing_TextBlob* textBlob = OH_Drawing_TextBlobCreateFromString(buf, font, TEXT_ENCODING_UTF8); \
        OH_Drawing_CanvasDrawTextBlob(canvas, textBlob, x, y);                                              \
        OH_Drawing_TextBlobDestroy(textBlob);                                                               \
        OH_Drawing_FontDestroy(font);                                                                       \
        free(buf);                                                                                          \
    } while (0)

#endif // COMMON_LOG_DRAW_H
