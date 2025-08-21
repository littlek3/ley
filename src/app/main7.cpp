#include <Cocoa/Cocoa.h>
#include "BTree.h"

int main(int argc, const char * argv[]) {
    @autoreleasepool {

        BTree<int,std::string> tree(2);
        tree.insert(10, "A");
        tree.insert(20, "B");
        tree.insert(5, "C");
        tree.insert(15, "D");

        NSApplication *app = [NSApplication sharedApplication];
        NSWindow *window = [[NSWindow alloc]
            initWithContentRect:NSMakeRect(0,0,800,600)
                      styleMask:(NSWindowStyleMaskTitled |
                                 NSWindowStyleMaskClosable |
                                 NSWindowStyleMaskResizable)
                        backing:NSBackingStoreBuffered
                          defer:NO];

        BTreeView *view = [[BTreeView alloc] initWithFrame:NSMakeRect(0,0,800,600)];
        view.tree = &tree;
        [window setContentView:view];
        [window makeKeyAndOrderFront:nil];

        [app run];
    }
    return 0;
}
