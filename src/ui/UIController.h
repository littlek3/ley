#ifndef UI_CONTROLLER_H
#define UI_CONTROLLER_H

#include "IconManager.h"
#include "GLIconRenderer.h"

// Cocoa 側（Objective-C / Swift）から呼びやすい C API を提供。
// すべて「GL コンテキストが current」な状態で呼んでください。
extern "C" {

// ハンドル（中身は C++ クラス）
typedef void* UIHandle;

// 生成/破棄
UIHandle UI_Create();
void     UI_Destroy(UIHandle h);

// ビューポート（NSView のリサイズ時に呼ぶ）
void UI_SetViewport(UIHandle h, int width, int height);

// 2D/3D 切替
void UI_SetPerspective(UIHandle h, bool enable);

// グリッド設定（列数・タイルピクセルサイズ）
void UI_SetGrid(UIHandle h, unsigned columns, float tilePx);

// データプロバイダ注入（所有権は UI 側）
// 内部で IconManager を持ち続けます。
void UI_SetIconProvider(UIHandle h, IconProvider* provider);

// 描画（offset から count 個）
// スクロールに応じて offset を動かす想定
void UI_Draw(UIHandle h, std::uint64_t offset, std::size_t count);

} // extern "C"

#endif // UI_CONTROLLER_H