#ifndef MC_MC_CODE_H
#define MC_MC_CODE_H

/* Memory card folder prefix: region key + product code. The PAL disc uses
 * "BE" (see Himuro), but MikuPan has always written PAL saves under "BA";
 * keep it so existing saves stay visible. Importing real PS2 saves will need
 * a BA/BE migration. */
#ifdef BUILD_EU_VERSION
#define KEYCODE "BA"
#define PRODUCT_CODE "SLES-50821"
#else
#define KEYCODE "BA"
#define PRODUCT_CODE "SLUS-20388"
#endif

#endif // MC_MC_CODE_H
