
#include <vorbis/vorbisfile.h>
#include <alsa/asoundlib.h>
#include "player.h"

snd_pcm_t *pcm_handle;


int BUFFER_SIZE=0;
snd_pcm_uframes_t frames;

const double clip_value = 1.15;
double mconst = 2147483647/clip_value;

float fabs_l(float in){
  if(in > 0)
    return in;
  return -in;
}

int setup_audio_interface(int channels, char* device, int rate){

	
	if ( snd_pcm_open(&pcm_handle, device,SND_PCM_STREAM_PLAYBACK, 0) < 0){
		return -1;
	} 
	if(snd_pcm_set_params(pcm_handle, SND_PCM_FORMAT_S32_LE,SND_PCM_ACCESS_RW_INTERLEAVED, channels, rate, 1, 500000)<0){
		return -1;
	}
	frames=1024;
	BUFFER_SIZE = frames;

  return 1;
}

void remove_audio_interface(){

  snd_pcm_drain(pcm_handle);
	snd_pcm_close(pcm_handle);
}

int write_buffer(int32_t* buff, long frms){
  int pcm;

  if ((pcm = snd_pcm_writei(pcm_handle, buff, frms)) == -EPIPE) {
			snd_pcm_prepare(pcm_handle);
		} else if (pcm < 0) {
			return -1;
		}
		return 1;

}

int play_song(char* path){

		OggVorbis_File vf;
  
	  float** buffer;
    int32_t card_buffer[BUFFER_SIZE<<1];
	  int err = ov_fopen(path, &vf);
   		if(err!=0){
   			return -1;
   		}
   
  long frms;
  int current_section;

	while((frms = ov_read_float(&vf, &buffer, BUFFER_SIZE,&current_section))!=0){

    if(frms > 0){

     float max_value = 0;
     for(int i=0;i<BUFFER_SIZE;i++){
        for(int c=0;c<2;c++){
    
            float buff = fabs_l(buffer[c][i]);
            if(buff>max_value){
                max_value = buff;
            }
        }
      }
      double mult=1;
    
      if(max_value > clip_value){
        mult = clip_value/max_value;
      }

      int32_t* dptr = card_buffer;
      for(int i=0;i<BUFFER_SIZE;i++){
        for(int c=0;c<2;c++){
          *dptr = ((((double)buffer[c][i]) * mult) * mconst);
          
          dptr++;
        }
      }
      write_buffer(card_buffer,frms);
    }
    

  }
	ov_clear(&vf);
  return 1;


}
