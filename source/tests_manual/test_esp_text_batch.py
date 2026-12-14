"""Run the production text, prepare and draw methods on a counting D3D stand-in."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
backend = (root / "src/render/backend.cpp").read_text()
text = (root / "src/render/backend_text.cpp").read_text()
# No device, engine, font rasterization, or platform DLLs in this host test.
harness = r"""
#include "skeet/font_cache.hpp"
#include "skeet/lagcomp/history_profile.hpp"
#include "skeet/core.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <stdexcept>
#include <vector>
namespace skeet::ui {
struct GlyphImage {
    float left=0, top=0, right=5, bottom=8;
    float u0=.1f, v0=.2f, u1=.3f, v1=.4f;
    int advance_first=0, advance_second=6;
};
class FontRuntime {
public:
    bool glyph(char32_t, GlyphImage&) const {return true;}
    int height() const {return 10;}
};
struct RenderVertex {
    float x,y;
    unsigned color;
    float u,v;
    bool operator==(const RenderVertex&) const = default;
};
struct IDirect3DBaseTexture9 {};
using IDirect3DTexture9 = IDirect3DBaseTexture9;
using D3DPRIMITIVETYPE = int;
enum { D3DPT_TRIANGLELIST=1, D3DPT_TRIANGLESTRIP, D3DPT_POINTLIST,
       D3DPT_LINELIST, D3DPT_LINESTRIP, D3DPT_TRIANGLEFAN };
constexpr bool FAILED(int value) {return value<0;}
struct Device {
    std::vector<RenderVertex> buffer, triangles;
    unsigned draws=0;
    void SetTexture(int, IDirect3DBaseTexture9*) {}
    void SetStreamSource(int, void*, int, int) {}
    void DrawPrimitive(int type, unsigned first, unsigned count) {
        ++draws;
        if (type == D3DPT_TRIANGLESTRIP) {
            assert(count==2);
            for (int i : {0,1,2,2,1,3}) triangles.push_back(buffer.at(first+i));
        } else {
            assert(type == D3DPT_TRIANGLELIST);
            for (unsigned i=0;i<3*count;++i) triangles.push_back(buffer.at(first+i));
        }
    }
};
struct RendererBackend {
    Device capture;
    Device* device_=&capture;
    void* buffer_=nullptr;
    bool connected_=false, grow_=false, mapped_=false;
    int primitive_=0;
    unsigned first_=0, count_=0, capacity_=2048;
    IDirect3DBaseTexture9 atlas, *texture_=nullptr;
    FontBackend* fonts;
    IDirect3DBaseTexture9* font_texture(FontLink&) {return &atlas;}
    int lock_buffer() {mapped_=true; return 0;}
    void vertex(float x,float y,unsigned color,float u,float v) {
        capture.buffer.push_back({x,y,color,u,v}); ++count_;
    }
    void flush(bool = false) {
        if (count_) draw(count_,first_);
        first_+=count_; count_=0; mapped_=false;
    }
    bool prepare(int,IDirect3DBaseTexture9*,unsigned,bool);
    void draw(unsigned,unsigned);
    void text(int,int,unsigned,unsigned,int,std::u16string_view);
};
"""
harness += backend[backend.index("bool RendererBackend::prepare("):backend.index("void RendererBackend::flush(")]
harness += text[text.index("namespace {"):text.index("IDirect3DTexture9* RendererBackend::font_texture")]
harness += text[text.index("void RendererBackend::text("):]
harness += r"""
int main() {
    using namespace skeet::ui;
    FontBackend fonts{};
    FontRuntime runtime;
    GlyphCache cache{};
    cache.runtime = &runtime;
    for (auto& f:fonts.default_fonts) f.cache=&cache;
    for (auto style : {esp_console_font_flag,esp_bold_font_flag,esp_default_font_flag})
    for (auto label : {u"RESOLVED",u"RESOLVING"})
    for (unsigned effect : {0u,8u,0x20u})
    for (int width : {0,24}) {
        RendererBackend reference{}, batched{};
        reference.fonts=batched.fonts=&fonts;
        reference.text(7,17,0xFF32DCFFu,4|effect,width,label);
        batched.text(7,17,0xFF32DCFFu,4|effect|style,width,label);
        reference.flush();
        batched.flush();
        assert(reference.capture.triangles==batched.capture.triangles);
        assert(batched.capture.draws==1);
        if (!width && !effect && style==esp_default_font_flag)
            std::printf("letters %zu, draws %u -> %u\n",std::u16string_view(label).size(),
                        reference.capture.draws,batched.capture.draws);
    }
    std::puts("ESP glyph positions, winding, color, UVs, clipping and effects: PASS");
}
"""
with tempfile.TemporaryDirectory() as temp:
    binary = Path(temp) / "esp_text"
    subprocess.run(["g++", "-std=c++20", "-O2", "-Iinclude", "src/font_cache.cpp", "-x", "c++", "-", "-o", binary],
                   input=harness, text=True, cwd=root, check=True)
    subprocess.run([binary], check=True)
