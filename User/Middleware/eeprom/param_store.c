#include "param_store.h"
#include "gd32e23x_fmc.h"
#include <string.h> // for memset/memcpy

/*
 * @brief  初始化参数
 * 从Flash读取参数，如果Flash为空(0xFF)或魔数不对，则加载默认值
 * @param  pParam: 指向用户结构体的指针
 */
void Param_Init(SystemParam_t *pParam)
{
    // 直接通过指针访问 Flash 地址
    SystemParam_t *pFlashParam = (SystemParam_t *)PARAM_FLASH_ADDR;

    // 检查 Flash 中的魔数是否正确
    if (pFlashParam->magic == PARAM_MAGIC_NUM) {
        // 魔数正确，说明之前保存过，直接拷贝到 RAM
        memcpy(pParam, pFlashParam, sizeof(SystemParam_t));
    } else {
        // 魔数错误（可能是第一次烧录芯片），加载默认值
        pParam->magic = PARAM_MAGIC_NUM;
        
        // --- 设置默认值 ---
        pParam->dispTheme = 0;

    }
}

/*
 * @brief  保存参数到 Flash 最后一页
 * @param  pParam: 指向需要保存的结构体指针
 */
void Param_Save(SystemParam_t *pParam)
{
    fmc_state_enum fmc_state = FMC_READY;
    uint32_t *pSource = (uint32_t *)pParam;
    uint32_t address = PARAM_FLASH_ADDR;
    uint32_t i;
    
    // 确保魔数是正确的
    pParam->magic = PARAM_MAGIC_NUM;

    /* 1. 解锁 FMC */
    fmc_unlock();

    /* 2. 清除潜在的标志位 */
    fmc_flag_clear(FMC_FLAG_END | FMC_FLAG_WPERR | FMC_FLAG_PGERR);

    /* 3. 擦除最后一页 */
    fmc_state = fmc_page_erase(PARAM_FLASH_ADDR);
    
    if (fmc_state != FMC_READY) {
        fmc_lock();
        return; // 擦除失败，直接返回
    }

    /* 4. 循环写入数据 */
    /* 计算需要写入的 32位 Word 数量。
       (sizeof + 3) / 4 是为了向上取整，确保不满4字节的尾部也被写入 */
    uint32_t words_to_write = (sizeof(SystemParam_t) + 3) / 4;

    for (i = 0; i < words_to_write; i++) {
        // 按字编程
        fmc_state = fmc_word_program(address, pSource[i]);
        
        if (fmc_state != FMC_READY) {
            break; // 写入出错，中断
        }
        
        address += 4; // 地址后移 4 字节
    }

    /* 5. 清除标志位并上锁 */
    fmc_flag_clear(FMC_FLAG_END | FMC_FLAG_WPERR | FMC_FLAG_PGERR);
    fmc_lock();
}