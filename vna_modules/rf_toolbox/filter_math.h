/* DipStick-F Filter Check universal. GPL-3.0-or-later.
 * Read-only analysis of log-magnitude samples on the integer-Hz S21 grid.
 * No global work arrays, allocation, extrapolation or hardware calls. */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#define FC_LEVELS 5
#define FC_FLOOR (-160.0f)
typedef enum { FC_AUTO=0, FC_LPF, FC_HPF, FC_BPF, FC_BRF, FC_TYPE_COUNT } fc_type_t;
typedef struct { double low,high; unsigned left,right; bool valid,split; } fc_band_t;
typedef struct {
  unsigned peak, notch;
  float peak_db, notch_db, reference_db, ripple, ripple_left, ripple_right;
  bool valid, reference_valid, ripple_valid, ripple_left_valid, ripple_right_valid;
  fc_type_t type;
  fc_band_t band[FC_LEVELS];
} fc_result_t;
static inline uint32_t fc_offset(uint32_t span,unsigned n,unsigned i) {
  return (uint32_t)((uint64_t)span*i/(n-1));
}
static inline double fc_cross(const float *db,uint32_t span,unsigned n,unsigned a,unsigned b,float level) {
  uint32_t x=fc_offset(span,n,a),y=fc_offset(span,n,b);
  return x+(double)(y-x)*(level-db[a])/(db[b]-db[a]);
}
/* Count all transitions, not just the two closest to a peak or notch.
 * Equality belongs to the passband. A plateau exactly on threshold may be
 * ambiguous in a real measurement; no extrapolation is made. */
typedef struct { unsigned count, a, b; bool first,last; } fc_edges_t;
static inline fc_edges_t fc_edges(const float *db,unsigned n,float level) {
  fc_edges_t e={0}; bool previous=db[0]>=level; e.first=previous;
  for(unsigned i=1;i<n;i++) {
    bool now=db[i]>=level;
    if(now!=previous) { if(e.count==0)e.a=i; else if(e.count==1)e.b=i; e.count++; }
    previous=now;
  }
  e.last=previous; return e;
}
static inline fc_type_t fc_pattern(fc_edges_t e) {
  if(e.count==1) return e.first&&!e.last?FC_LPF:!e.first&&e.last?FC_HPF:FC_AUTO;
  if(e.count==2) return !e.first&&!e.last?FC_BPF:e.first&&e.last?FC_BRF:FC_AUTO;
  return FC_AUTO;
}
static inline bool fc_reject_ref(const float *db,unsigned n,unsigned notch,float *ref) {
  if(!notch||notch+1==n)return false;
  float l=db[0],r=db[notch+1];
  for(unsigned i=1;i<notch;i++)if(db[i]>l)l=db[i];
  for(unsigned i=notch+2;i<n;i++)if(db[i]>r)r=db[i];
  *ref=fminf(l,r); /* weaker of the two measured passband maxima */
  return *ref>FC_FLOOR;
}
static inline bool fc_auto_runs(fc_edges_t e,unsigned n) {
  if(e.count==1)return e.a>=3&&n-e.a>=3;
  if(e.count==2)return e.a>=3&&e.b-e.a>=3&&n-e.b>=3;
  return false;
}
/* AUTO is deliberately conservative: at least 6 dB contrast, 3 samples per
 * region, 1 dB endpoint margin from the -3 dB threshold, unique candidate.
 * These are screening heuristics, not proof of circuit topology. */
static inline fc_type_t fc_auto_type(const float *db,unsigned n,const fc_result_t *r) {
  float level=r->peak_db-3.0f; fc_edges_t e=fc_edges(db,n,level);
  fc_type_t t=fc_pattern(e),candidate=FC_AUTO; unsigned choices=0;
  bool margin=fabsf(db[0]-level)>=1&&fabsf(db[n-1]-level)>=1;
  if(t!=FC_AUTO&&t!=FC_BRF&&margin&&fc_auto_runs(e,n)&&r->peak_db-r->notch_db>=6) {
    /* Avoid classifying a shallow sweep of an asymmetric notch as LPF/HPF
     * when the apparent stopband has a strong recovery towards the edge. */
    if((t!=FC_LPF||db[n-1]-r->notch_db<3)&&(t!=FC_HPF||db[0]-r->notch_db<3)) {candidate=t;choices++;}
  }
  float ref;
  if(fc_reject_ref(db,n,r->notch,&ref)&&ref-r->notch_db>=6) {
    level=ref-3; e=fc_edges(db,n,level);
    if(fc_pattern(e)==FC_BRF&&fc_auto_runs(e,n)&&db[0]>=level+1&&db[n-1]>=level+1) {candidate=FC_BRF;choices++;}
  }
  return choices==1?candidate:FC_AUTO;
}
static inline bool fc_ripple(const float *db,unsigned n,uint32_t span,double lo,double hi,float *v) {
  if(!(hi>lo))return false;
  double guard=(hi-lo)*0.1;lo+=guard;hi-=guard;
  unsigned count=0;float min=0,max=0;
  for(unsigned i=0;i<n;i++) {
    uint32_t x=fc_offset(span,n,i);
    if(x<lo||x>hi)continue;
    if(!count){min=max=db[i];}else{if(db[i]<min)min=db[i];if(db[i]>max)max=db[i];}
    count++;
  }
  if(count<3)return false;
  *v=max-min;return true;
}
static inline bool fc_analyze_mode(const float *db,unsigned n,uint32_t span,fc_type_t mode,fc_result_t *r) {
  *r=(fc_result_t){0};
  if(!db||n<3||n>201||span<n-1||(unsigned)mode>=FC_TYPE_COUNT)return false;
  for(unsigned i=0;i<n;i++) {
    if(!isfinite(db[i])||db[i]<FC_FLOOR||db[i]>400.0f)return false;
    if(db[i]>db[r->peak])r->peak=i;
    if(db[i]<db[r->notch])r->notch=i;
  }
  r->peak_db=db[r->peak];r->notch_db=db[r->notch];
  if(r->peak_db<=FC_FLOOR)return false;
  r->valid=true;r->type=mode==FC_AUTO?fc_auto_type(db,n,r):mode;
  if(r->type==FC_AUTO)return true;
  r->reference_db=r->peak_db;
  if(r->type==FC_BRF&&!fc_reject_ref(db,n,r->notch,&r->reference_db))return true;
  r->reference_valid=true;
  static const unsigned levels[FC_LEVELS]={3,6,20,40,60};
  for(unsigned k=0;k<FC_LEVELS;k++) {
    fc_band_t *b=&r->band[k];float level=r->reference_db-levels[k];
    if(level<=FC_FLOOR)continue;
    fc_edges_t e=fc_edges(db,n,level);
    if(fc_pattern(e)!=r->type) {b->split=e.count>(r->type==FC_LPF||r->type==FC_HPF?1u:2u);continue;}
    /* A crossing bracket containing a numerically clipped sample is not
     * a reliable interpolation; leave it unavailable. */
    if(db[e.a-1]<=FC_FLOOR||db[e.a]<=FC_FLOOR||
       (e.count==2&&(db[e.b-1]<=FC_FLOOR||db[e.b]<=FC_FLOOR)))continue;
    double a=fc_cross(db,span,n,e.a-1,e.a,level);
    if(r->type==FC_LPF){b->low=0;b->high=a;b->left=0;b->right=e.a-1;}
    else if(r->type==FC_HPF){b->low=a;b->high=span;b->left=e.a;b->right=n-1;}
    else {b->low=a;b->high=fc_cross(db,span,n,e.b-1,e.b,level);b->left=e.a;b->right=e.b-1;}
    /* BRF region must enclose the measured deepest notch, BPF the peak. */
    if((r->type==FC_BRF&&(r->notch<b->left||r->notch>b->right))||
       (r->type==FC_BPF&&(r->peak<b->left||r->peak>b->right)))continue;
    b->valid=b->high>b->low;
  }
  fc_band_t *b=&r->band[0];
  if(b->valid) {
    if(r->type==FC_BRF) {
      r->ripple_left_valid=fc_ripple(db,n,span,0,b->low,&r->ripple_left);
      r->ripple_right_valid=fc_ripple(db,n,span,b->high,span,&r->ripple_right);
      r->ripple_valid=r->ripple_left_valid&&r->ripple_right_valid;
      if(r->ripple_valid)r->ripple=fmaxf(r->ripple_left,r->ripple_right);
    }else r->ripple_valid=fc_ripple(db,n,span,b->low,b->high,&r->ripple);
  }
  return true;
}
/* Keep the alpha1 API for its BPF unit tests and other callers. */
static inline bool fc_analyze(const float *db,unsigned n,uint32_t span,fc_result_t *r) {
  return fc_analyze_mode(db,n,span,FC_BPF,r);
}
/* Average slope magnitude between the -3 and -20 dB crossings. Frequencies
 * are actual programmed Hz, not index ratios. The log1p series avoids
 * cancellation for high-Q filters without introducing double log/libm. */
static inline bool fc_slope(const fc_result_t *r,uint32_t start,bool high,float *dec,float *oct) {
  if(!r->band[0].valid||!r->band[2].valid||r->type==FC_AUTO||
     (r->type==FC_LPF&&!high)||(r->type==FC_HPF&&high))return false;
  double a=start+(high?r->band[0].high:r->band[0].low);
  double b=start+(high?r->band[2].high:r->band[2].low);
  double fmin=a<b?a:b,delta=fabs(b-a);
  if(fmin<=0||delta<1)return false;
  float x=(float)(delta/fmin),ln=x<0.001f?x*(1-x*0.5f+x*x/3):logf(1+x);
  if(!(ln>0)||!isfinite(ln))return false;
  *dec=17*2.302585093f/ln;*oct=17*0.693147181f/ln;
  return isfinite(*dec)&&isfinite(*oct);
}
