// 例: BTreeView.mm (Objective-C++)
#import <Cocoa/Cocoa.h>
#include "BTree.h"  // C++ BTree

@interface BTreeView : NSView
@property BTree<int, std::string>* tree;
@end

@implementation BTreeView

- (void)drawRect:(NSRect)dirtyRect {
    [super drawRect:dirtyRect];
    
    if (!self.tree) return;
    
    [self drawNode:self.tree->root atX:100 y:50 level:0];
}

- (void)drawNode:(BTreeNode<int, std::string>*)node atX:(float)x y:(float)y level:(int)level {
    if (!node) return;
    
    // ノードの矩形を描画
    NSRect rect = NSMakeRect(x, y, 60, 30);
    [[NSColor lightGrayColor] setFill];
    NSRectFill(rect);
    
    // キーを描画
    for (int i=0; i<node->numKeys; i++) {
        NSString* keyStr = [NSString stringWithFormat:@"%d", node->keys[i]];
        [keyStr drawAtPoint:NSMakePoint(x+5 + i*20, y+5) withAttributes:nil];
    }
    
    // 子ノードへの線を描画
    for (int i=0; i<=node->numKeys; i++) {
        BTreeNode<int, std::string>* child = node->children[i];
        if (child) {
            NSBezierPath* line = [NSBezierPath bezierPath];
            [line moveToPoint:NSMakePoint(x+30, y)];
            [line lineToPoint:NSMakePoint(x+30, y-50)];
            [line stroke];
            
            // 再帰描画
            [self drawNode:child atX:x-30 + i*60 y:y-50 level:level+1];
        }
    }
}

@end