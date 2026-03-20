#ifndef TARGET_CONFIG_LPDDR4_H

#define TARGET_CONFIG_LPDDR4_H



#if !defined(DSF_LPDDR3)





    #define DSF_MIN_SUPPORTED_DDR_TRAINING_FREQ     547200
    #define DSF_MAX_SUPPORTED_DDR_TRAINING_FREQ     2092800
    	

    

    #define DSF_PXI_TRAINING_EN                          0

    #define DSF_INCLUDE_SED                              1

    

    

    #define DSF_CA_VREF_TRAINING_EN                      0

    #define DSF_CA_VREF_TRAINING_LOG                     0

    

    //Write Leveling Training related flags

    

    #define DSF_WRLVL_TRAINING_EN                        1

    #define DSF_WRLVL_TRAINING_LOG                       1

    

    //#define DSF_RCW_TRAINING_LOG moved to target_config_rpm.h  

    #define DSF_RCW_TRAINING_LOG                         1

    

    #define DSF_WRITE_DCC_TRAINING_EN                    1    //DCC training at the beginning

    #define DSF_DCC_TRAINING_DQ_DCC_EN                   1    //DQ DCC disabled.

    #define DSF_DCC_TRAINING_DQ_DCC_LOG                  1

    #define DSF_DCC_TRAINING_CA_DCC_EN                   1    //CA DCC enabled.

    #define DSF_DCC_TRAINING_CA_DCC_LOG                  1

    

    #define DSF_SMALL_EYE_DETECTION_LOG					 0

    

    #define DSF_RD_DQDQS_TRAINING_EN                     1

    #define DSF_RD_DQDQS_TRAINING_LOG                    1

    #define DSF_RD_DQDQS_TRAINING_LOG_HIST				 0

    #define DSF_CLK_DCC_RD_DQDQS                         0

    #define DSF_CLK_DCC_RD_DQDQS_LOG                     0

    #define DSF_RD_DQDQS_DCC                             1

    #define DSF_RD_DQDQS_DCC_LOG                         1

    #define DSF_RD_DQDQS_COARSE_FINE_PLOT                0

    #define DSF_RD_DQDQS_COARSE_FINE_PLOT_FREQ           1804800

    

    #define DSF_RD_MPVREF_TRAINING_EN					 1

    #define DSF_RD_MPVREF_TRAINING_LOG					 1

    

    #define DSF_RD_HPVREF_TRAINING_EN                    1

    #define DSF_RD_HPVREF_TRAINING_LOG_IN                1 & DSF_RD_HPVREF_TRAINING_EN  & DSF_TRAINING_LOG_EN                                  

    #define DSF_RD_HPVREF_TRAINING_LOG_HIST_IN	         0 & DSF_RD_HPVREF_TRAINING_EN  & DSF_TRAINING_LOG_EN & DSF_RD_HPVREF_TRAINING_LOG_IN  

    #define DSF_RD_HPVREF_TRAINING_LOG_BEFORE            0 & DSF_RD_HPVREF_TRAINING_EN  & DSF_TRAINING_LOG_EN                                  

    #define DSF_RD_HPVREF_TRAINING_LOG_AFTER             0 & DSF_RD_HPVREF_TRAINING_EN  & DSF_TRAINING_LOG_EN                                  

    #define DSF_RD_DQDQS_TRAINING_LOG_BEFORE			 0 

    #define DSF_RD_DQDQS_TRAINING_LOG_AFTER				 0

    

    #define DSF_WR_VREF_BYTE_MODE_EN					 1

    #define DSF_WR_DQDQS_TRAINING_EN                     1

    #define DSF_WR_DQDQS_TRAINING_LOG                    1

    #define DSF_WR_DQDQS_TRAINING_LOG_BEFORE             0

    #define DSF_WR_DQDQS_TRAINING_LOG_AFTER              0

    #define DSF_WR_DQDQS_TRAINING_LOG_HIST_IN	         0

    #define DSF_WR_DQDQS_TRAINING_TDQS2DQ_CAL_EN         1    //WR dqdqs training for band0.

    #define DSF_WR_DQDQS_TRAINING_TDQS2DQ_CAL_LOG        1    

    #define DSF_WR_DQ_DCC_TRAINING_EN                    0

    #define DSF_WR_DQ_DCC_TRAINING_LOG                   0

    #define DSF_WR_DQS_DCC_TRAINING_EN                   0

    #define DSF_WR_DQS_DCC_TRAINING_LOG                  0

    #define DSF_WR_DQS_IO_DCC_TRAINING_EN                0

    #define DSF_WR_DQS_IO_DCC_TRAINING_LOG               0

    #define DSF_WR_DQDQS_COARSE_FINE_PLOT                0

    #define DSF_WR_DQDQS_COARSE_FINE_PLOT_FREQ           1804800



#endif



#endif



