#ifndef SND_MAPLAY_HPP
#define SND_MAPLAY_HPP

#include <stddef.h>

enum e_version { MPEG2_LSF, MPEG1 };
enum e_mode { stereo, joint_stereo, dual_channel, single_channel };
enum e_sample_frequency { fourtyfour_point_one, fourtyeight, thirtytwo };
enum e_syncmode { INITIAL_SYNC, STRICT_SYNC };
enum e_channels { both, left, right, downmix };

namespace usnd
{
class CUnknownMpeg0;
}

class Crc16
{
public:
    Crc16(void) { crc = 0xFFFF; }
    void add_bits(unsigned int bitstring, unsigned int length);
    unsigned short checksum(void)
    {
        unsigned short sum = crc;

        crc = 0xFFFF;
        return sum;
    }
    unsigned short crc;
};

class Ibitstream
{
public:
    Ibitstream(usnd::CUnknownMpeg0 *po_Reader, unsigned int uiUnknown);
    ~Ibitstream();
    bool get_header(unsigned int *headerstring, e_syncmode syncmode);
    bool read_frame(unsigned int bytesize);
    unsigned int get_bits(unsigned int number_of_bits);
    void set_syncword(unsigned int syncword0);
    bool read(void *pv_Data, unsigned int uiSize, unsigned int *p_uiNbRead);
    usnd::CUnknownMpeg0 *m_poReader;
    unsigned int  m_uiUnknown4;
    unsigned int  buffer[433];
    unsigned int  framesize;
    unsigned int *wordpointer;
    unsigned int  bitindex;
    unsigned int  syncword;
    bool          single_ch_mode;
    int           current_frame_number;
    bool          copy;
};

class Header
{
public:
    Header(void);
    ~Header();
    bool read_header(Ibitstream *stream, Crc16 **crcp);
    e_version version(void) const { return h_version; }
    unsigned int layer(void) const { return h_layer; }
    e_mode mode(void) const { return h_mode; }
    unsigned int number_of_subbands(void) const { return h_number_of_subbands; }
    unsigned int intensity_stereo_bound(void) const { return h_intensity_stereo_bound; }
    bool checksum_ok(void) const { return checksum == crc->checksum(); }
    unsigned int       h_layer;
    unsigned int       h_protection_bit;
    unsigned int       h_bitrate_index;
    unsigned int       h_padding_bit;
    unsigned int       h_mode_extension;
    e_version          h_version;
    e_mode             h_mode;
    e_sample_frequency h_sample_frequency;
    unsigned int       h_number_of_subbands;
    unsigned int       h_intensity_stereo_bound;
    bool               h_copyright;
    bool               h_original;
    bool               initial_sync;
    Crc16             *crc;
    unsigned int      *offset;
    unsigned short     checksum;
    unsigned int       framesize;
    unsigned int       nSlots;
};

class Args
{
public:
    virtual ~Args() {}
};
class MPEG_Args : public Args
{
public:
    MPEG_Args(void)
    {
        stream = NULL;
        MPEGheader = NULL;
        which_c = both;
        use_own_scalefactor = false;
        scalefactor = 32768.0f;
        stdout_mode = false;
        verbose_mode = false;
    }
    Ibitstream *stream;
    Header     *MPEGheader;
    e_channels  which_c;
    bool        use_own_scalefactor;
    float       scalefactor;
    bool        stdout_mode;
    bool        verbose_mode;
};

class Obuffer
{
public:
    Obuffer(unsigned int uiNbChannels, MPEG_Args *maplay_args);
    ~Obuffer();
    float *FUN_0043a5b0(unsigned int *p_uiSize);
    void write_buffer(int fd);
    unsigned int m_a2_uiPos[2];
    unsigned int m_uiNbChannels;
    unsigned int m_uiSize;
    float       *m_p_fBuffer;
};
Obuffer *create_obuffer(MPEG_Args *maplay_args);

class SynthesisFilter
{
public:
    SynthesisFilter(unsigned int channelnumber, float scalefactor = 32768.0f);
    void calculate_pcm_samples(Obuffer *buffer);
    float        v1[512];
    float        v2[512];
    float       *actual_v;
    unsigned int actual_write_pos;
    float        samples[32];
    unsigned int channel;
    float        scalefactor;
};

class Subband
{
public:
    virtual void read_allocation(Ibitstream *stream, Header *header, Crc16 *crc) = 0;
    virtual void read_scalefactor(Ibitstream *stream, Header *header) = 0;
    virtual bool read_sampledata(Ibitstream *stream) = 0;
    virtual bool put_next_sample(e_channels channels, SynthesisFilter *filter1, SynthesisFilter *filter2) = 0;
};

class SubbandLayer1 : public Subband
{
public:
    SubbandLayer1(unsigned int subbandnumber);
    virtual void read_allocation(Ibitstream *stream, Header *header, Crc16 *crc);
    virtual void read_scalefactor(Ibitstream *stream, Header *header);
    virtual bool read_sampledata(Ibitstream *stream);
    virtual bool put_next_sample(e_channels channels, SynthesisFilter *filter1, SynthesisFilter *filter2);
    unsigned int subbandnumber;
    unsigned int samplenumber;
    unsigned int allocation;
    float scalefactor;
    unsigned int samplelength;
    float sample;
    float factor;
    float offset;
};

class SubbandLayer1IntensityStereo : public SubbandLayer1
{
public:
    SubbandLayer1IntensityStereo(unsigned int subbandnumber);
    virtual void read_allocation(Ibitstream *stream, Header *header, Crc16 *crc);
    virtual void read_scalefactor(Ibitstream *stream, Header *header);
    virtual bool read_sampledata(Ibitstream *stream);
    virtual bool put_next_sample(e_channels channels, SynthesisFilter *filter1, SynthesisFilter *filter2);
    float channel2_scalefactor;
};

class SubbandLayer1Stereo : public SubbandLayer1
{
public:
    SubbandLayer1Stereo(unsigned int subbandnumber);
    virtual void read_allocation(Ibitstream *stream, Header *header, Crc16 *crc);
    virtual void read_scalefactor(Ibitstream *stream, Header *header);
    virtual bool read_sampledata(Ibitstream *stream);
    virtual bool put_next_sample(e_channels channels, SynthesisFilter *filter1, SynthesisFilter *filter2);
    unsigned int channel2_allocation;
    float channel2_scalefactor;
    unsigned int channel2_samplelength;
    float channel2_sample;
    float channel2_factor;
    float channel2_offset;
};

class SubbandLayer2 : public Subband
{
public:
    SubbandLayer2(unsigned int subbandnumber);
    virtual void read_allocation(Ibitstream *stream, Header *header, Crc16 *crc);
    virtual void read_scalefactor(Ibitstream *stream, Header *header);
    virtual bool read_sampledata(Ibitstream *stream);
    virtual bool put_next_sample(e_channels channels, SynthesisFilter *filter1, SynthesisFilter *filter2);
    virtual void read_scalefactor_selection(Ibitstream *stream, Crc16 *crc);
    unsigned int subbandnumber;
    unsigned int allocation;
    unsigned int scfsi;
    float scalefactor1;
    float scalefactor2;
    float scalefactor3;
    unsigned int codelength;
    const float *groupingtable;
    float factor;
    unsigned int groupnumber;
    unsigned int samplenumber;
    float samples[3];
    float c;
    float d;
};

class SubbandLayer2IntensityStereo : public SubbandLayer2
{
public:
    SubbandLayer2IntensityStereo(unsigned int subbandnumber);
    virtual void read_allocation(Ibitstream *stream, Header *header, Crc16 *crc);
    virtual void read_scalefactor(Ibitstream *stream, Header *header);
    virtual bool read_sampledata(Ibitstream *stream);
    virtual bool put_next_sample(e_channels channels, SynthesisFilter *filter1, SynthesisFilter *filter2);
    virtual void read_scalefactor_selection(Ibitstream *stream, Crc16 *crc);
    unsigned int channel2_scfsi;
    float channel2_scalefactor1;
    float channel2_scalefactor2;
    float channel2_scalefactor3;
};

class SubbandLayer2Stereo : public SubbandLayer2
{
public:
    SubbandLayer2Stereo(unsigned int subbandnumber);
    virtual void read_allocation(Ibitstream *stream, Header *header, Crc16 *crc);
    virtual void read_scalefactor(Ibitstream *stream, Header *header);
    virtual bool read_sampledata(Ibitstream *stream);
    virtual bool put_next_sample(e_channels channels, SynthesisFilter *filter1, SynthesisFilter *filter2);
    virtual void read_scalefactor_selection(Ibitstream *stream, Crc16 *crc);
    unsigned int channel2_allocation;
    unsigned int channel2_scfsi;
    float channel2_scalefactor1;
    float channel2_scalefactor2;
    float channel2_scalefactor3;
    bool channel2_grouping;
    unsigned int channel2_codelength;
    const float *channel2_groupingtable;
    float channel2_factor;
    float channel2_samples[3];
    float channel2_c;
    float channel2_d;
};

class Bit_Reserve
{
public:
    Bit_Reserve(void);
    ~Bit_Reserve();
    unsigned int  offset;
    unsigned int  totbit;
    unsigned int  buf_byte_idx;
    unsigned int *buf;
    unsigned int  buf_bit_idx;
    unsigned int *putmask;
};

typedef struct
{
    unsigned int part2_3_length;
    unsigned int big_values;
    unsigned int global_gain;
    unsigned int scalefac_compress;
    unsigned int window_switching_flag;
    unsigned int block_type;
    unsigned int mixed_block_flag;
    unsigned int table_select[3];
    unsigned int subblock_gain[3];
    unsigned int region0_count;
    unsigned int region1_count;
    unsigned int preflag;
    unsigned int scalefac_scale;
    unsigned int count1table_select;
} gr_info_s;
typedef struct
{
    unsigned int main_data_begin;
    unsigned int private_bits;
    struct
    {
        unsigned int scfsi[4];
        gr_info_s    gr[2];
    } ch[2];
} III_side_info_t;
typedef struct
{
    int l[23];
    int s[3][13];
} III_scalefac_t[2];

class LayerIII_Decoder
{
public:
    LayerIII_Decoder(Ibitstream *stream0, Header *header0, SynthesisFilter *filtera, SynthesisFilter *filterb, Obuffer *buffer0, e_channels which_ch0);
    ~LayerIII_Decoder();
    void decode(void);
    int              is_1d[576];
    float            ro[2][32][18];
    float            lr[2][32][18];
    float            out_1d[576];
    float            prevblck[2][576];
    float            k[2][576];
    int              nonzero[2];
    Ibitstream      *stream;
    Header          *header;
    SynthesisFilter *filter1;
    SynthesisFilter *filter2;
    Obuffer         *buffer;
    e_channels       which_channels;
    Bit_Reserve      br;
    III_side_info_t *si;
    III_scalefac_t   scalefac;
    unsigned int     max_gr;
    int              frame_start;
    int              part2_start;
    unsigned int     channels;
    unsigned int     first_channel;
    unsigned int     last_channel;
    unsigned int     sfreq;
};

#endif
