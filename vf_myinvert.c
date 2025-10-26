#include "libavutil/opt.h"
#include "libavutil/common.h"
#include "avfilter.h"
#include "filters.h"
#include "video.h"

typedef struct MyInvertContext {
    const AVClass *class;
    int strength;
} MyInvertContext;

#define OFFSET(x) offsetof(MyInvertContext, x)
#define FLAGS AV_OPT_FLAG_VIDEO_PARAM|AV_OPT_FLAG_FILTERING_PARAM

static const AVOption myinvert_options[] = {
    { "strength", "set effect strength", OFFSET(strength), AV_OPT_TYPE_INT, {.i64=50}, 0, 100, FLAGS },
    { NULL }
};

AVFILTER_DEFINE_CLASS(myinvert);

static const enum AVPixelFormat pix_fmts[] = {
    AV_PIX_FMT_RGB24,
    AV_PIX_FMT_RGBA,
    AV_PIX_FMT_NONE
};

static int filter_frame(AVFilterLink *inlink, AVFrame *in)
{
    AVFilterContext *ctx = inlink->dst;
    MyInvertContext *s = ctx->priv;
    AVFilterLink *outlink = ctx->outputs[0];
    AVFrame *out;
    int x, y;
    float strength_factor = s->strength / 100.0f;

    out = ff_get_video_buffer(outlink, outlink->w, outlink->h);
    if (!out) {
        av_frame_free(&in);
        return AVERROR(ENOMEM);
    }
    av_frame_copy_props(out, in);

    if (in->format == AV_PIX_FMT_RGB24) {
        for (y = 0; y < in->height; y++) {
            uint8_t *src_row = in->data[0] + y * in->linesize[0];
            uint8_t *dst_row = out->data[0] + y * out->linesize[0];
            
            for (x = 0; x < in->width; x++) {
                int offset = x * 3;
                uint8_t r = src_row[offset + 0];
                uint8_t g = src_row[offset + 1];
                uint8_t b = src_row[offset + 2];
                
                int inv_r = 255 - r;
                int inv_g = 255 - g;
                int inv_b = 255 - b;
                
                dst_row[offset + 0] = r + (inv_r - r) * strength_factor;
                dst_row[offset + 1] = g + (inv_g - g) * strength_factor;
                dst_row[offset + 2] = b + (inv_b - b) * strength_factor;
            }
        }
    } else if (in->format == AV_PIX_FMT_RGBA) {
        for (y = 0; y < in->height; y++) {
            uint8_t *src_row = in->data[0] + y * in->linesize[0];
            uint8_t *dst_row = out->data[0] + y * out->linesize[0];
            
            for (x = 0; x < in->width; x++) {
                int offset = x * 4;
                uint8_t r = src_row[offset + 0];
                uint8_t g = src_row[offset + 1];
                uint8_t b = src_row[offset + 2];
                uint8_t a = src_row[offset + 3];
                
                int inv_r = 255 - r;
                int inv_g = 255 - g;
                int inv_b = 255 - b;
                
                dst_row[offset + 0] = r + (inv_r - r) * strength_factor;
                dst_row[offset + 1] = g + (inv_g - g) * strength_factor;
                dst_row[offset + 2] = b + (inv_b - b) * strength_factor;
                dst_row[offset + 3] = a;
            }
        }
    }

    av_frame_free(&in);
    return ff_filter_frame(outlink, out);
}

static const AVFilterPad myinvert_inputs[] = {
    {
        .name         = "default",
        .type         = AVMEDIA_TYPE_VIDEO,
        .filter_frame = filter_frame,
    },
};

const FFFilter ff_vf_myinvert = {
    .p.name          = "myinvert",
    .p.description   = NULL_IF_CONFIG_SMALL("My custom pixel filter"),
    .p.priv_class    = &myinvert_class,
    .priv_size       = sizeof(MyInvertContext),
    FILTER_INPUTS(myinvert_inputs),
    FILTER_OUTPUTS(ff_video_default_filterpad),
    FILTER_PIXFMTS_ARRAY(pix_fmts),
};