// Made by tools/train_vibration_model.py. Do not edit by hand.
// Inputs: rms_x, rms_y, rms_z, peak, crest
#pragma once

const int MODEL_INPUTS = 5;
const float MODEL_MEAN[5] = {0.472131f, 0.381921f, 0.210584f, 2.356717f, 3.472133f};
const float MODEL_STD[5] = {0.208837f, 0.172196f, 0.097299f, 1.359059f, 0.683435f};
const float MODEL_WEIGHT[5] = {1.095464f, 1.424814f, 0.814056f, 0.868794f, 2.136115f};
const float MODEL_BIAS = 1.598999f;
