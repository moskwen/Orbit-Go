// Decode one local clip at a time with the firmware's FFmpeg 4 libraries.
// stdout is a bounded pipe to the UI. No audio, no networking.
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswscale/swscale.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
int main(int argc,char**argv){
 AVFormatContext *fmt=NULL; AVDictionary *opts=NULL;
 if(argc!=2||argv[1][0]!='/')return 1;
 av_dict_set(&opts,"protocol_whitelist","file",0);
 if(avformat_open_input(&fmt,argv[1],NULL,&opts)<0||avformat_find_stream_info(fmt,NULL)<0)return 2;
 int ix=av_find_best_stream(fmt,AVMEDIA_TYPE_VIDEO,-1,-1,NULL,0);
 if(ix<0)return 3;
 AVStream*st=fmt->streams[ix];
 const AVCodec*codec=avcodec_find_decoder(st->codecpar->codec_id);
 if(!codec)return 4;
 AVCodecContext *ctx=avcodec_alloc_context3(codec);
 if(!ctx||avcodec_parameters_to_context(ctx,st->codecpar)<0||ctx->width>1280||ctx->height>960)return 5;
 ctx->thread_count=1;
 if(avcodec_open2(ctx,codec,NULL)<0)return 6;
 AVFrame*f=av_frame_alloc(); AVPacket*p=av_packet_alloc();
 struct SwsContext*sc=NULL;static unsigned char frame[320*240*2];
 int stride=640,step=1,n=0,shown=0;
 double rate=av_q2d(st->avg_frame_rate);
 if(rate>12&&rate<150)step=(int)(rate/12+.5);
 if(!f||!p)return 7;
 while(shown<144&&av_read_frame(fmt,p)>=0){
  if(p->stream_index==ix&&avcodec_send_packet(ctx,p)>=0){
   while(avcodec_receive_frame(ctx,f)==0){
    if(n++%step)continue;
    if(f->width<1||f->height<1||f->width>1280||f->height>960)return 8;
    int w=320,h=240;
    if(f->width*240>320*f->height)h=320*f->height/f->width;else w=240*f->width/f->height;
    w&=~1;h&=~1;
    sc=sws_getCachedContext(sc,f->width,f->height,f->format,w,h,AV_PIX_FMT_RGB565LE,SWS_FAST_BILINEAR,NULL,NULL,NULL);
    if(!sc)return 9;
    uint8_t*dst=frame+(240-h)/2*stride+(320-w);
    sws_scale(sc,(const uint8_t*const*)f->data,f->linesize,0,f->height,&dst,&stride);
    if(fwrite(frame,1,sizeof frame,stdout)!=sizeof frame)return 10;
    fflush(stdout);shown++;
   }
  }
  av_packet_unref(p);
 }
 return shown?0:11;
}
