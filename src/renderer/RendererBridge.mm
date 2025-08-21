//Objective-C++: Cocoa から呼び出す実装
#import "RendererBridge.h"
#include "Renderer.h"

@implementation RendererBridge {
    Renderer* cppRenderer;
}

- (instancetype)init {
    if (self = [super init]) {
        cppRenderer = new Renderer();
    }
    return self;
}

- (void)dealloc {
    delete cppRenderer;
}

- (void)draw2D {
    cppRenderer->draw2D();
}

- (void)draw3D {
    cppRenderer->draw3D();
}

@end
