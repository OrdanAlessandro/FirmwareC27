#ifndef SAVE_REG_I_H
#define SAVE_REG_I_H
                    
#define save_reg_i		puts=r0;\
						r0=i0;\
						puts=r0;\
                  		r0=i1;\
						puts=r0;\
						r0=i2;\
						puts=r0;\
						r0=i3;\
						puts=r0;\
						r0=i4;\
						puts=r0;\
						r0=i5;\
						puts=r0;\
						r0=i6;\
						puts=r0;\
						r0=gets(8)

                        
#define restore_reg_i	r0=gets(1);\
						i6=r0;\
						r0=gets(2);\
						i5=r0;\
						r0=gets(3);\
						i4=r0;\
						r0=gets(4);\
						i3=r0;\
						r0=gets(5);\
						i2=r0;\
						r0=gets(6);\
						i1=r0;\
						r0=gets(7);\
						i0=r0;\
						r0=gets(8);\
						alter(8)
						
#endif