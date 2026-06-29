#include "ser_mfcc.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef SER_MFCC_PI
#define SER_MFCC_PI 3.14159265358979323846f
#endif

#define SER_MFCC_EPS 1.0e-10f

float ser_mfcc_feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES];

static uint8_t ser_mfcc_is_initialized = 0U;
static float hamming_window[SER_MFCC_FRAME_LEN];
static float mel_filter[SER_MFCC_N_MELS][SER_MFCC_FFT_BINS];
static float dct_matrix[SER_MFCC_N_MFCC][SER_MFCC_N_MELS];
static float fft_real[SER_MFCC_FFT_SIZE];
static float fft_imag[SER_MFCC_FFT_SIZE];
static float mfcc_base[SER_MFCC_N_MFCC][SER_MFCC_TARGET_FRAMES];

static float hz_to_mel_slaney(float hz)
{
    const float f_sp = 200.0f / 3.0f;
    const float min_log_hz = 1000.0f;
    const float min_log_mel = min_log_hz / f_sp;
    const float logstep = 1.8562979903656263f / 27.0f; /* log(6.4) / 27 */

    if(hz < min_log_hz) {
        return hz / f_sp;
    }

    return min_log_mel + logf(hz / min_log_hz) / logstep;
}

static float mel_to_hz_slaney(float mel)
{
    const float f_sp = 200.0f / 3.0f;
    const float min_log_hz = 1000.0f;
    const float min_log_mel = min_log_hz / f_sp;
    const float logstep = 1.8562979903656263f / 27.0f; /* log(6.4) / 27 */

    if(mel < min_log_mel) {
        return mel * f_sp;
    }

    return min_log_hz * expf(logstep * (mel - min_log_mel));
}

static void init_hamming_window(void)
{
    uint32_t i;

    for(i = 0U; i < SER_MFCC_FRAME_LEN; i++) {
        hamming_window[i] = 0.54f - 0.46f * cosf((2.0f * SER_MFCC_PI * (float)i) / (float)(SER_MFCC_FRAME_LEN - 1U));
    }
}

static void init_dct_matrix(void)
{
    uint32_t k;
    uint32_t n;

    for(k = 0U; k < SER_MFCC_N_MFCC; k++) {
        float scale = (0U == k) ? sqrtf(1.0f / (float)SER_MFCC_N_MELS) :
                                  sqrtf(2.0f / (float)SER_MFCC_N_MELS);

        for(n = 0U; n < SER_MFCC_N_MELS; n++) {
            dct_matrix[k][n] = scale * cosf((SER_MFCC_PI * (float)k * ((2.0f * (float)n) + 1.0f)) /
                                            (2.0f * (float)SER_MFCC_N_MELS));
        }
    }
}

static void init_mel_filter(void)
{
    float mel_points[SER_MFCC_N_MELS + 2U];
    float hz_points[SER_MFCC_N_MELS + 2U];
    float mel_min = hz_to_mel_slaney(0.0f);
    float mel_max = hz_to_mel_slaney((float)SER_MFCC_SAMPLE_RATE / 2.0f);
    uint32_t i;
    uint32_t j;

    memset(mel_filter, 0, sizeof(mel_filter));

    for(i = 0U; i < (SER_MFCC_N_MELS + 2U); i++) {
        mel_points[i] = mel_min + (mel_max - mel_min) * (float)i / (float)(SER_MFCC_N_MELS + 1U);
        hz_points[i] = mel_to_hz_slaney(mel_points[i]);
    }

    for(i = 0U; i < SER_MFCC_N_MELS; i++) {
        float lower = hz_points[i];
        float center = hz_points[i + 1U];
        float upper = hz_points[i + 2U];
        float enorm = 2.0f / (upper - lower);

        for(j = 0U; j < SER_MFCC_FFT_BINS; j++) {
            float freq = ((float)SER_MFCC_SAMPLE_RATE * (float)j) / (float)SER_MFCC_FFT_SIZE;
            float weight = 0.0f;

            if((freq >= lower) && (freq <= center)) {
                weight = (freq - lower) / (center - lower);
            } else if((freq > center) && (freq <= upper)) {
                weight = (upper - freq) / (upper - center);
            }

            if(weight > 0.0f) {
                mel_filter[i][j] = weight * enorm;
            }
        }
    }
}

void ser_mfcc_init(void)
{
    if(ser_mfcc_is_initialized) {
        return;
    }

    init_hamming_window();
    init_dct_matrix();
    init_mel_filter();
    ser_mfcc_is_initialized = 1U;
}

static void fft_radix2_1024(float *real, float *imag)
{
    uint32_t i;
    uint32_t j = 0U;
    uint32_t len;

    for(i = 1U; i < SER_MFCC_FFT_SIZE; i++) {
        uint32_t bit = SER_MFCC_FFT_SIZE >> 1U;

        while(0U != (j & bit)) {
            j ^= bit;
            bit >>= 1U;
        }
        j ^= bit;

        if(i < j) {
            float tr = real[i];
            float ti = imag[i];
            real[i] = real[j];
            imag[i] = imag[j];
            real[j] = tr;
            imag[j] = ti;
        }
    }

    for(len = 2U; len <= SER_MFCC_FFT_SIZE; len <<= 1U) {
        uint32_t half = len >> 1U;
        float angle = -2.0f * SER_MFCC_PI / (float)len;
        float wlen_r = cosf(angle);
        float wlen_i = sinf(angle);
        uint32_t start;

        for(start = 0U; start < SER_MFCC_FFT_SIZE; start += len) {
            float wr = 1.0f;
            float wi = 0.0f;
            uint32_t k;

            for(k = 0U; k < half; k++) {
                uint32_t even = start + k;
                uint32_t odd = even + half;
                float ur = real[even];
                float ui = imag[even];
                float vr = real[odd] * wr - imag[odd] * wi;
                float vi = real[odd] * wi + imag[odd] * wr;
                float next_wr;

                real[even] = ur + vr;
                imag[even] = ui + vi;
                real[odd] = ur - vr;
                imag[odd] = ui - vi;

                next_wr = wr * wlen_r - wi * wlen_i;
                wi = wr * wlen_i + wi * wlen_r;
                wr = next_wr;
            }
        }
    }
}

static float pcm_sample_to_float(const int16_t *pcm, uint32_t pcm_len, uint32_t index, float software_gain)
{
    float value;

    if(index >= pcm_len) {
        return 0.0f;
    }

    value = ((float)pcm[index] * software_gain) / 32768.0f;

    if(value > 1.0f) {
        value = 1.0f;
    } else if(value < -1.0f) {
        value = -1.0f;
    }

    return value;
}

static void compute_delta(float src[SER_MFCC_N_MFCC][SER_MFCC_TARGET_FRAMES],
                          float dst[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES],
                          uint32_t dst_offset,
                          uint8_t order)
{
    int32_t coeff_index;
    uint32_t c;
    uint32_t t;

    for(c = 0U; c < SER_MFCC_N_MFCC; c++) {
        for(t = 0U; t < SER_MFCC_TARGET_FRAMES; t++) {
            float acc = 0.0f;

            for(coeff_index = -4; coeff_index <= 4; coeff_index++) {
                int32_t source_t = (int32_t)t + coeff_index;
                float coeff;

                if(source_t < 0) {
                    source_t = 0;
                } else if(source_t >= (int32_t)SER_MFCC_TARGET_FRAMES) {
                    source_t = (int32_t)SER_MFCC_TARGET_FRAMES - 1;
                }

                if(1U == order) {
                    coeff = (float)coeff_index / 60.0f;
                } else {
                    coeff = ((3.0f * (float)(coeff_index * coeff_index)) - 20.0f) / 462.0f;
                }

                acc += coeff * src[c][source_t];
            }

            dst[dst_offset + c][t] = acc;
        }
    }
}

static void normalize_feature(float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES])
{
    uint32_t c;
    uint32_t t;
    float sum = 0.0f;
    float sq_sum = 0.0f;
    float count = (float)(SER_MFCC_FEATURE_CHANNELS * SER_MFCC_TARGET_FRAMES);
    float mean;
    float std;

    for(c = 0U; c < SER_MFCC_FEATURE_CHANNELS; c++) {
        for(t = 0U; t < SER_MFCC_TARGET_FRAMES; t++) {
            sum += feature[c][t];
        }
    }

    mean = sum / count;

    for(c = 0U; c < SER_MFCC_FEATURE_CHANNELS; c++) {
        for(t = 0U; t < SER_MFCC_TARGET_FRAMES; t++) {
            float diff = feature[c][t] - mean;
            sq_sum += diff * diff;
        }
    }

    std = sqrtf(sq_sum / count);
    if(std < 1.0e-6f) {
        std = 1.0e-6f;
    }

    for(c = 0U; c < SER_MFCC_FEATURE_CHANNELS; c++) {
        for(t = 0U; t < SER_MFCC_TARGET_FRAMES; t++) {
            feature[c][t] = (feature[c][t] - mean) / std;
        }
    }
}

void ser_mfcc_extract_39x98(const int16_t *pcm, uint32_t pcm_len, float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES])
{
    ser_mfcc_extract_39x98_with_gain(pcm, pcm_len, 1.0f, feature);
}

void ser_mfcc_extract_39x98_with_gain(const int16_t *pcm,
                                      uint32_t pcm_len,
                                      float software_gain,
                                      float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES])
{
    uint32_t frame;
    uint32_t i;
    uint32_t mel;
    uint32_t coeff;

    ser_mfcc_init();

    for(frame = 0U; frame < SER_MFCC_TARGET_FRAMES; frame++) {
        uint32_t frame_start = frame * SER_MFCC_HOP_LEN;
        float log_mel[SER_MFCC_N_MELS];

        for(i = 0U; i < SER_MFCC_FRAME_LEN; i++) {
            fft_real[i] = pcm_sample_to_float(pcm, pcm_len, frame_start + i, software_gain) * hamming_window[i];
            fft_imag[i] = 0.0f;
        }

        for(i = SER_MFCC_FRAME_LEN; i < SER_MFCC_FFT_SIZE; i++) {
            fft_real[i] = 0.0f;
            fft_imag[i] = 0.0f;
        }

        fft_radix2_1024(fft_real, fft_imag);

        for(mel = 0U; mel < SER_MFCC_N_MELS; mel++) {
            float energy = 0.0f;

            for(i = 0U; i < SER_MFCC_FFT_BINS; i++) {
                float power = ((fft_real[i] * fft_real[i]) + (fft_imag[i] * fft_imag[i])) / (float)SER_MFCC_FFT_SIZE;
                energy += mel_filter[mel][i] * power;
            }

            if(energy < SER_MFCC_EPS) {
                energy = SER_MFCC_EPS;
            }
            log_mel[mel] = logf(energy);
        }

        for(coeff = 0U; coeff < SER_MFCC_N_MFCC; coeff++) {
            float value = 0.0f;

            for(mel = 0U; mel < SER_MFCC_N_MELS; mel++) {
                value += dct_matrix[coeff][mel] * log_mel[mel];
            }

            mfcc_base[coeff][frame] = value;
            feature[coeff][frame] = value;
        }
    }

    compute_delta(mfcc_base, feature, SER_MFCC_N_MFCC, 1U);
    compute_delta(mfcc_base, feature, SER_MFCC_N_MFCC * 2U, 2U);
    normalize_feature(feature);
}

void ser_mfcc_debug_print(float feature[SER_MFCC_FEATURE_CHANNELS][SER_MFCC_TARGET_FRAMES])
{
    uint32_t c;
    uint32_t t;
    float min_value = feature[0][0];
    float max_value = feature[0][0];
    float sum = 0.0f;
    float sq_sum = 0.0f;
    float count = (float)(SER_MFCC_FEATURE_CHANNELS * SER_MFCC_TARGET_FRAMES);
    float mean;
    float std;

    for(c = 0U; c < SER_MFCC_FEATURE_CHANNELS; c++) {
        for(t = 0U; t < SER_MFCC_TARGET_FRAMES; t++) {
            float value = feature[c][t];

            if(value < min_value) {
                min_value = value;
            }
            if(value > max_value) {
                max_value = value;
            }
            sum += value;
        }
    }

    mean = sum / count;

    for(c = 0U; c < SER_MFCC_FEATURE_CHANNELS; c++) {
        for(t = 0U; t < SER_MFCC_TARGET_FRAMES; t++) {
            float diff = feature[c][t] - mean;
            sq_sum += diff * diff;
        }
    }

    std = sqrtf(sq_sum / count);

    printf("MFCC 39x98 stats: min=%.4f max=%.4f mean=%.4f std=%.4f\r\n",
           min_value,
           max_value,
           mean,
           std);
    printf("MFCC sample: c0[0]=%.4f c0[1]=%.4f c13[0]=%.4f c26[0]=%.4f\r\n",
           feature[0][0],
           feature[0][1],
           feature[13][0],
           feature[26][0]);
}
