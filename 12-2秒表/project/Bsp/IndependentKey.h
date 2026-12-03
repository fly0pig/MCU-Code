#ifndef __INDEPENDENTKEY_H__
#define __INDEPENDENTKEY_H__

/* 阻塞版：消抖 + 等待释放，一次按下只返回一次 */
unsigned char IndependentKey(void);

/* 非阻塞版：只返回当前按下的键码，0 表示无键
   配合 10ms 轮询 + 边沿检测使用 */
unsigned char IndependentKey_GetEvent(void);

#endif