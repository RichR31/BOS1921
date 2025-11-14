/*
 * All rights reserved, (c) 2025, This software was developed and is the property of BOREAS TECHNOLOGIES INC.
 * Any use, reproduction and modification of this source code must be in compliance with BOREAS TECHNOLOGIES INC.
 */
#pragma once

#include "bos1921.h"


/**
 * @brief Obtain a copy of the current feedback configuration.
 *
 * @note Ususally used to determine the appropriate stop function to call.
 *
 * @param handle                The BOS1921 handle.
 * @param currenFeedback        Pointer to a BosFeedback structure to fill with the current feedback configuration.
 *
 * @return True if the operation was successful, false otherwise.
 */
bool bos1921OutputGetCurrentFeedback(Bos1921Handle handle, BosFeedback* currenFeedback);

/**
 * @brief Tigger an haptic feedback previously armed.
 *
 * @param[in] handle            The BOS1921 handle.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputTrigger(Bos1921Handle handle);

/**
 * @brief Arm a FIFO haptic feedback configuration.
 *
 * @param[in] handle            The BOS1921 handle.
 * @param[in] samplingRateKHz   The sampling rate in kHz.
 * @param[in] fifoCtrl          Pointer to the feedback configuration to play.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputArmFifo(Bos1921Handle handle, uint32_t samplingRateKHz, const FifoCtrl* fifoCtrl);

/**
 * @brief Arm a RAM haptic feedback configuration.
 *
 * @param[in] handle            The BOS1921 handle.
 * @param[in] ramCtrl           Pointer to the feedback configuration to play.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputArmRamSynthesis(Bos1921Handle handle, const RamCtrl* ramCtrl);

/**
 * @brief Arm a RAM haptic feedback configuration.
 *
 * @param[in] handle            The BOS1921 handle.
 * @param[in] samplingRateKHz   The sampling rate in kHz.
 * @param[in] ramCtrl           Pointer to the feedback configuration to play.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputArmRamPlayback(Bos1921Handle handle, uint32_t samplingRateKHz, const RamCtrl* ramCtrl);


/**
 * @brief Arm and trigger a FIFO haptic feedback configuration in one step.
 *
 * @param[in] handle            The BOS1921 handle.
 * @param[in] samplingRateKHz   The sampling rate in kHz.
 * @param[in] fifoCtrl          Pointer to the feedback configuration to play.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputPlayFifo(Bos1921Handle handle, uint32_t samplingRateKHz, const FifoCtrl* fifoCtrl);

/**
 * @brief Arm and trigger a RAM haptic feedback configuration in one step.
 *
 * @param[in] handle            The BOS1921 handle.
 * @param[in] ramCtrl           Pointer to the feedback configuration to play.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputPlayRamSynthesis(Bos1921Handle handle, const RamCtrl* ramCtrl);

/**
 * @brief Arm and trigger a RAM haptic feedback configuration in one step.
 *
 * @param[in] handle            The BOS1921 handle.
 * @param[in] samplingRateKHz   The sampling rate in kHz.
 * @param[in] ramCtrl           Pointer to the feedback configuration to play.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputPlayRamPlayback(Bos1921Handle handle, uint32_t samplingRateKHz, const RamCtrl* ramCtrl);

/**
 * @brief Stops a continuous haptic feedback that is currently playing.
 *
 * @param[in] handle   The BOS1921 handle.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputStopFifo(Bos1921Handle handle);

/**
 * @brief Stops a continuous haptic feedback that is currently playing.
 *
 * @param[in] handle   The BOS1921 handle.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputStopRamSynthesis(Bos1921Handle handle);

/**
 * @brief Stops a continuous haptic feedback that is currently playing.
 *
 * @param[in] handle   The BOS1921 handle.
 *
 * @return true if the operation was successful, false otherwise.
 */
bool bos1921OutputStopRamPlayback(Bos1921Handle handle);
