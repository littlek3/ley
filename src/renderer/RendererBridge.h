//Objective-C++: Cocoa 向けインターフェイス
#import <Foundation/Foundation.h>

@interface RendererBridge : NSObject
- (instancetype)init;
- (void)draw2D;
- (void)draw3D;
@end