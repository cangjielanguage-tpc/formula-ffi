package formula

let RGB_565: Int32 = 2
let BGRA_8888: Int32 = 5
// 渲染位图单边最大像素数，与 microtex 上游 MAX_RENDER_DIM 钳位值保持一致
let MAX_GRAPHIC_DIM: UInt32 = 8192

public enum ColorFormat {
    | COLOR_FORMAT_RGB_565
    | COLOR_FORMAT_BGRA_8888
}

public class Graphic2D {
    var g2: CPointer<UInt8>
    var h: UInt32
    var w: UInt32
    var cf: Int32
    var paddingLeft: UInt32
    var paddingTop: UInt32

    public prop width: UInt32 {
        get() {
            w
        }
    }

    public prop height: UInt32 {
        get() {
            h
        }
    }

    public init(render: Render, colorFormat: ColorFormat) {
        this(render, colorFormat, 2, 2, 1, 0)
    }

    public init(render: Render, colorFormat: ColorFormat, padding: UInt32) {
        this(render, colorFormat, padding, padding, padding, padding)
    }

    public init(render: Render, colorFormat: ColorFormat, top: UInt32, right: UInt32, bottom: UInt32, left: UInt32) {
        var w = render.getWidth()
        var h = render.getHeight()
        if (w > MAX_GRAPHIC_DIM || h > MAX_GRAPHIC_DIM ||
            left > MAX_GRAPHIC_DIM - w || right > MAX_GRAPHIC_DIM - w - left ||
            top > MAX_GRAPHIC_DIM - h || bottom > MAX_GRAPHIC_DIM - h - top) {
            throw Exception("bitmap size with padding exceeds limit ${MAX_GRAPHIC_DIM}")
        }
        this.w = w + left + right
        this.h = h + top + bottom
        this.paddingLeft = left
        this.paddingTop = top
        this.cf = match (colorFormat) {
            case COLOR_FORMAT_RGB_565 => RGB_565
            case COLOR_FORMAT_BGRA_8888 => BGRA_8888
        }
        g2 = unsafe { initGraphics2D_ffi(this.w, this.h, this.cf) }
        if (g2.isNull()) {
            throw Exception("initGraphics2D_ffi failed to create bitmap ${this.w}x${this.h}")
        }
    }

    public func getG2(): CPointer<UInt8> {
        return g2
    }

    public func getColorFormat(): Int32 {
        return cf
    }

    public func release(): Unit {
        if (g2.isNull()) {
            return
        }
        unsafe { destroyGraphics2D_ffi(g2) }
        g2 = unsafe { CPointer<UInt8>() }
    }

}
