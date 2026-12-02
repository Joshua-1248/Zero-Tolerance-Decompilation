#include <X11/Xlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A separate X11 client to exercise the real window-manager protocol. */
int main(void) {
    Display *d = XOpenDisplay(NULL);
    Window root, parent, *children = NULL;
    unsigned n = 0;
    Window target = 0;
    if (!d) return 2;
    root = DefaultRootWindow(d);
    if (!XQueryTree(d, root, &root, &parent, &children, &n)) {
        XCloseDisplay(d);
        return 3;
    }
    for (unsigned i = 0; i < n; i++) {
        char *name = NULL;
        if (XFetchName(d, children[i], &name) && name) {
            if (strstr(name, "Zero Tolerance - RE5 Native Map Inspector"))
                target = children[i];
            XFree(name);
        }
        if (target) break;
    }
    if (children) XFree(children);
    if (!target) { XCloseDisplay(d); return 4; }
    {
        XEvent event;
        Atom wm = XInternAtom(d, "WM_PROTOCOLS", False);
        Atom close = XInternAtom(d, "WM_DELETE_WINDOW", False);
        memset(&event, 0, sizeof(event));
        event.xclient.type = ClientMessage;
        event.xclient.window = target;
        event.xclient.message_type = wm;
        event.xclient.format = 32;
        event.xclient.data.l[0] = (long)close;
        event.xclient.data.l[1] = CurrentTime;
        if (!XSendEvent(d, target, False, NoEventMask, &event)) {
            XCloseDisplay(d); return 5;
        }
        XFlush(d);
    }
    XCloseDisplay(d);
    return 0;
}
