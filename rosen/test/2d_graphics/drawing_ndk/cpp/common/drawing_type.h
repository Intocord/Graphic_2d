//
// Created on 2024/7/12.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".
#ifndef DRAWINGNDKTEST5_0_DRAWINGTYPE_H
#define DRAWINGNDKTEST5_0_DRAWINGTYPE_H
typedef enum  DrawingType {
    DrawingTypeAttachBoth = 0,
    DrawingTypeAttachPen,
    DrawingTypeAttachBrush,
    DrawingTypeEnd,

};
#endif //DRAWINGNDKTEST5_0_DRAWINGTYPE_H
