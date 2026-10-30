#pragma once
#ifndef UI_ICON_H
#define UI_ICON_H

#include "raylib.h"
#include "UIIconData.h"

inline Image taoHinhIconUngDung() {
    return LoadImageFromMemory(".png", library_icon_png, library_icon_png_len);
}

inline void thietLapIconCuaSo() {
    Image icon = taoHinhIconUngDung();
    if (icon.data) SetWindowIcon(icon);
    UnloadImage(icon);
}

inline Texture2D& textureIconUngDung(bool taiNeuCan = true) {
    static Texture2D texture = {};
    if (taiNeuCan && texture.id == 0) {
        Image icon = taoHinhIconUngDung();
        if (icon.data) texture = LoadTextureFromImage(icon);
        UnloadImage(icon);
    }
    return texture;
}

inline void veIconUngDung(Rectangle rect) {
    if (rect.width <= 0 || rect.height <= 0) return;

    Texture2D texture = textureIconUngDung();
    if (texture.id == 0) return;

    float size = rect.width < rect.height ? rect.width : rect.height;
    Rectangle destination = {
        rect.x + (rect.width - size) * 0.5f,
        rect.y + (rect.height - size) * 0.5f,
        size,
        size
    };
    DrawTexturePro(texture,
                   { 0, 0, (float)texture.width, (float)texture.height },
                   destination, { 0, 0 }, 0, WHITE);
}

inline void giaiPhongIconUngDung() {
    Texture2D& texture = textureIconUngDung(false);
    if (texture.id != 0) {
        UnloadTexture(texture);
        texture = {};
    }
}

inline void veIconUngDung(float x, float y, float size) {
    veIconUngDung(Rectangle{ x, y, size, size });
}

#endif // UI_ICON_H
