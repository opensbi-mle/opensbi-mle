#include <sbi/sbi_console.h>
#include <sbi/sbi_ecall.h>
#include <sbi/sbi_ecall_interface.h>
#include <sbi/sbi_error.h>
#include <sbi/sbi_platform.h>
#include <sbi/sbi_trap.h>
#include <sbi/sbi_ml.h>
#include <sbi/riscv_asm.h>

#include <stddef.h>
#include <riscv_vector.h>

#define assert(val,str) if(!(val)){sbi_panic(str);}

void matmul_rvv(double *a, double *b, double *c, int n, int m, int p) {
  size_t vlmax = __riscv_vsetvlmax_e64m1();
  for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j) {
      double *ptr_a = &a[i * p];
      double *ptr_b = &b[j];
      int k = p;
      // Set accumulator to  zero.
      vfloat64m1_t vec_s = __riscv_vfmv_v_f_f64m1(0.0, vlmax);
      vfloat64m1_t vec_zero = __riscv_vfmv_v_f_f64m1(0.0, vlmax);
      for (size_t vl; k > 0; k -= vl, ptr_a += vl, ptr_b += vl * m) {
        vl = __riscv_vsetvl_e64m1(k);

        // Load row a[i][k..k+vl)
        vfloat64m1_t vec_a = __riscv_vle64_v_f64m1(ptr_a, vl);
        // Load column b[k..k+vl)[j]
        vfloat64m1_t vec_b =
          __riscv_vlse64_v_f64m1(ptr_b, sizeof(double) * m, vl);

        // Accumulate dot product of row and column. If vl < vlmax we need to
        // preserve the existing values of vec_s, hence the tu policy.
        vec_s = __riscv_vfmacc_vv_f64m1_tu(vec_s, vec_a, vec_b, vl);
      }

      // Final accumulation.
      vfloat64m1_t vec_sum =
        __riscv_vfredusum_vs_f64m1_f64m1(vec_s, vec_zero, vlmax);
      double sum = __riscv_vfmv_f_s_f64m1_f64(vec_sum);
      c[i * m + j] = sum;
    }
}

static inline int matmul(Tensor *dst, Tensor *src1, Tensor *src2)
{
    int h1 = src1->shape[0];
    int w1 = src1->shape[1];

    int h2 = src2->shape[0];
    int w2 = src2->shape[1];

    // assert(w1 == h2, "w1 ==h2");
    if(w1 == h2){
      sbi_printf("w1: %d == h2: %d\n",w1,h2);
    }else
      sbi_printf("w1: %d == h2: %d\n",w1,h2);

    int hout = dst->shape[0];
    int wout = dst->shape[1];

    // assert(hout == h1 && wout == w2, "hout == h1 && wout == w2");
    if(hout == h1 && wout == w2){
      sbi_printf("hout: %d == h1: %d && wout:%d == w2: %d\n",hout,h1,wout,w2);
    }else
      sbi_printf("hout: %d == h1: %d && wout: %d == w2: %d\n",hout,h1,wout,w2);

    float16_t *psrc1 = (float16_t *)src1->data;
    float16_t *psrc2 = (float16_t *)src2->data;
    float16_t *pdst = (float16_t *)dst->data;

    int vl;
    for(int i = 0; i < h1; i++) {
        for (int j = 0; j < w2; j += vl) {
            vl = __riscv_vsetvl_e16m4(w2 - j);

            vfloat32m8_t _sum = __riscv_vfmv_v_f_f32m8(0.f, vl);
            int offset_dst = i * w2 + j;
            float16_t *_psrc1_off = psrc1 + i * w1;
            float16_t *_psrc2_off = psrc2 + j;
            for (int k = 0; k < w1; k++) {
                float16_t _src1 = *_psrc1_off;
                vfloat16m4_t _src2 = __riscv_vle16_v_f16m4(_psrc2_off, vl);
                _sum = __riscv_vfwmacc_vf_f32m8(_sum, _src1, _src2, vl);
                _psrc1_off++;
                _psrc2_off += w2;
                sbi_printf("%d\n",*((int *)dst->data+k));
            }
            __riscv_vse16_v_f16m4(pdst+offset_dst, __riscv_vfncvt_f_f_w_f16m4(_sum, vl), vl);
        }
    }

    return 0;
}

static int sbi_ecall_ml_handler(unsigned long extid, unsigned long funcid,
				    struct sbi_trap_regs *regs,
				    struct sbi_ecall_return *out)
{
	switch (funcid) {
	case SBI_EXT_ML_MATMUL: {
		sbi_printf("ML_LOG: arg0 %ld, arg1 %ld\n",regs->a0, regs->a1);
		// out->value=regs->a0+regs->a1;
    matmul((Tensor *)regs->a0,(Tensor *)regs->a1,(Tensor *)regs->a2);
    break;
		}
	}
	return 0;
}

struct sbi_ecall_extension ecall_ml;

static int sbi_ecall_ml_register_extensions(void)
{
	return sbi_ecall_register_extension(&ecall_ml);
}

struct sbi_ecall_extension ecall_ml = {
	.name			= "ml",
	.extid_start		= SBI_EXT_ML,
	.extid_end		= SBI_EXT_ML,
	.register_extensions	= sbi_ecall_ml_register_extensions,
	.handle			= sbi_ecall_ml_handler,
};
