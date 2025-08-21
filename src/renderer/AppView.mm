//Objective-C++: NSViewの描画で C++ Renderer を利用
#import "AppView.h"
#import "RendererBridge.h"

@implementation AppView {
    RendererBridge* renderer;
}

- (instancetype)initWithFrame:(NSRect)frame {
    if (self = [super initWithFrame:frame]) {
        renderer = [[RendererBridge alloc] init];
    }
    return self;
}

- (void)drawRect:(NSRect)dirtyRect {
    [[NSColor blackColor] setFill];
    NSRectFill(dirtyRect);

    // ここで 2D / 3D を切り替えて呼び出し可能
    [renderer draw2D];
    //[renderer draw3D];
}

@end