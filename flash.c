#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/extensions/Xrender.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* Configuration Parameters */
#define FLASH_DURATION_US 100000 /* 100 milliseconds (0.1s) */
#define FLASH_OPACITY     0.15f  /* 15% white tint */

int main(int argc, char *argv[]) {
    Display *dpy;
    int screen;
    Window root, win;
    XSetWindowAttributes attr;
    XVisualInfo vinfo;
    XRenderPictFormat *format;
    Picture picture;
    XRenderColor render_color;
    Pixmap pixmap;
    GC gc;

    dpy = XOpenDisplay(NULL);
    if (!dpy) {
        fprintf(stderr, "oxwm-flash: Unable to open X display\n");
        return 1;
    }

    screen = DefaultScreen(dpy);
    root = RootWindow(dpy, screen);

    if (!XMatchVisualInfo(dpy, screen, 32, TrueColor, &vinfo)) {
        fprintf(stderr, "oxwm-flash: ARGB visual not found, falling back to default visual\n");
        vinfo.visual = DefaultVisual(dpy, screen);
        vinfo.depth = DefaultDepth(dpy, screen);
    }

    attr.override_redirect = True;
    attr.colormap = XCreateColormap(dpy, root, vinfo.visual, AllocNone);
    attr.border_pixel = 0;
    attr.background_pixel = 0;

    win = XCreateWindow(
        dpy,
        root,
        0, 0,                                          /* X, Y */
        DisplayWidth(dpy, screen),                    
        DisplayHeight(dpy, screen),                   
        0,                                             /* Border width */
        vinfo.depth,                                   /* Color Depth */
        InputOutput,                                  
        vinfo.visual,                                 
        CWOverrideRedirect | CWColormap | CWBorderPixel | CWBackPixel,
        &attr
    );

    XWMHints *wm_hints = XAllocWMHints();
    if (wm_hints) {
        wm_hints->flags = InputHint;
        wm_hints->input = False; 
        XSetWMHints(dpy, win, wm_hints);
        XFree(wm_hints);
    }

    format = XRenderFindVisualFormat(dpy, vinfo.visual);
    if (format) {
        pixmap = XCreatePixmap(dpy, win, DisplayWidth(dpy, screen), DisplayHeight(dpy, screen), vinfo.depth);
        picture = XRenderCreatePicture(dpy, pixmap, format, 0, NULL);

        render_color.red   = (unsigned short)(65535 * FLASH_OPACITY);
        render_color.green = (unsigned short)(65535 * FLASH_OPACITY);
        render_color.blue  = (unsigned short)(65535 * FLASH_OPACITY);
        render_color.alpha = (unsigned short)(65535 * FLASH_OPACITY);

        XRenderFillRectangle(dpy, PictOpSrc, picture, &render_color, 0, 0,
                             DisplayWidth(dpy, screen), DisplayHeight(dpy, screen));

        XSetWindowBackgroundPixmap(dpy, win, pixmap);
        XFreePixmap(dpy, pixmap);
        XRenderFreePicture(dpy, picture);
    } else {
        XSetWindowBackground(dpy, win, WhitePixel(dpy, screen));
    }

    XMapRaised(dpy, win);
    XFlush(dpy);

    usleep(FLASH_DURATION_US);

    XUnmapWindow(dpy, win);
    XDestroyWindow(dpy, win);
    XCloseDisplay(dpy);

    return 0;
}

