/*
 * Copyright (c) 2006-2026, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2026-06-02     RT-Thread    first version
 */

#include <rtthread.h>

#define DBG_TAG "main"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

//创建线程
rt_thread_t thread1 = RT_NULL;
rt_thread_t thread2 = RT_NULL;


//线程执行函数
void thread1_entry(void *param)
{
    rt_uint32_t count1 = 0;
    while(1)
    {
        rt_kprintf("thread1 is running, count1 = %d\n", count1++);
        rt_thread_mdelay(1000);         //延时相当于手动挂起当前线程
    }
}
void thread2_entry(void *param)
{
    rt_uint32_t count2 = 0;
    while(1)
    {
        rt_kprintf("thread2 is running, count2 = %d\n", count2++);
    //    rt_thread_mdelay(1000);
    }
}


int main(void)
{
    // 实验1 -- 调整时间片的大小
    thread1 = rt_thread_create("thread1", thread1_entry, RT_NULL, 1024, 25, 10);
    thread2 = rt_thread_create("thread2", thread2_entry, RT_NULL, 1024, 25, 100);
    // 实验2 -- 调整优先级的大小
    // thread1 = rt_thread_create("thread1", thread1_entry, RT_NULL, 1024, 24, 10);
    // thread2 = rt_thread_create("thread2", thread2_entry, RT_NULL, 1024, 25, 10);    
    if(thread1 != RT_NULL && thread2 != RT_NULL)
    {
        rt_thread_startup(thread1);
        rt_thread_startup(thread2);
    }
    return RT_EOK;
}
