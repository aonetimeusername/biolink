#include "tasks.h"
#include <stdio.h>
#include <string.h>

#define OPTION "Type the option; F4 skip if it is on a diagram"
#define MARKS "e.g. 3; F4 skip"
const task_info tasks[T_COUNT] = {
 [T_MCQ]={"Multiple choice (A-D)",5,{"Question","Option A","Option B","Option C","Option D"},{"Stem; describe any diagram/table in words",OPTION,OPTION,OPTION,OPTION},30,false},
 [T_LONG]={"Long answer (marks)",3,{"Question","Marks (optional)","Data / context (optional)"},{"Whole question with its command word",MARKS,"e.g. table values, what the diagram shows"},6,false},
 [T_DEFINE]={"Define a term",2,{"Term","Topic (optional)"},{"e.g. transpiration, pollination, zygote","e.g. plant transport; else F4"},2,false},
 [T_COMPARE]={"Compare / differences",3,{"First","Second","Feature (optional)"},{"e.g. xylem, sexual, wind-pollinated","e.g. phloem, asexual, insect-pollinated","e.g. structure, pollen; else F4"},4,false},
 [T_FLOWER]={"Flower part and function",2,{"Part(s)","Flower type (optional)"},{"e.g. anther, stigma, ovary, sepal","insect- or wind-pollinated; else F4"},2,false},
 [T_TRANSPIRE]={"Transpiration: effect of a factor",3,{"Factor changed","Change (optional)","Method (optional)"},{"e.g. humidity, wind, light, temperature","e.g. increased, 20 to 30 deg C","e.g. potometer, mass loss; else F4"},6,false},
 [T_PLAN]={"Plan an investigation",3,{"Aim / question","Apparatus given (optional)","Marks (optional)"},{"e.g. effect of temperature on germination","e.g. potometer, lamp, ruler; else F4",MARKS},6,false},
 [T_VARIABLES]={"Variables / control / fair test",2,{"Investigation","What to find (optional)"},{"e.g. wind speed and transpiration","e.g. controlled variables; else F4"},2,false},
 [T_ERRORS]={"Errors and improvements",2,{"Method or results","Problem seen (optional)"},{"What the student did","e.g. air bubble, anomalous result"},2,false},
 [T_TABLE]={"Results table / graph",3,{"Data","Variables + units (optional)","Task (optional)"},{"e.g. 10 C: 2.1, 20 C: 3.4, 30 C: 5.0","e.g. temperature / C, distance / mm","plot, trend, read off, conclude; F4"},6,false},
 [T_CALC]={"Calculation: mean, %, rate",3,{"Calculate","Values","Units (optional)"},{"e.g. mean, % change, rate of uptake","e.g. 12, 14, 13 or 2.5 g -> 2.1 g","e.g. mm per min; else F4"},4,false},
 [T_DRAW]={"Drawing / magnification",3,{"Specimen or task","Measured length (optional)","Actual length / mag (optional)"},{"e.g. magnification of flower drawing","e.g. drawing line 65 mm","e.g. actual 13 mm, or x5"},6,false},
 [T_TEST]={"Test: method and result",2,{"Test for","Sample (optional)"},{"e.g. starch, reducing sugar, protein","e.g. a leaf, seeds, fruit juice"},2,false},
};

bool task_number_valid(const char *value) { return value && value[0]; }

static const char *given(const char *value,const char *fallback) { return value[0]?value:fallback; }

bool task_prompt(task_id id,const char v[][TASK_VALUE],char *out,size_t size) {
    if(id<0||id>=T_COUNT||size<2)return false;
    out[0]=0;
    switch(id){
    case T_MCQ:
        if(v[1][0]||v[2][0]||v[3][0]||v[4][0])
            snprintf(out,size,"Multiple-choice question, one correct answer: %s A) %s B) %s C) %s D) %s. Give ANSWER: <letter> first, then why it is correct and why each other option is wrong.",v[0],given(v[1],"(not typed)"),given(v[2],"(not typed)"),given(v[3],"(not typed)"),given(v[4],"(not typed)"));
        else
            snprintf(out,size,"Multiple-choice question, one correct answer: %s (The options A-D are on a diagram or table that I cannot type.) Give the correct answer in words and how to recognise the right option.",v[0]);
        break;
    case T_LONG:snprintf(out,size,"Exam question%s%s%s: %s%s%s Answer to earn every mark: one marking point per line, at least as many points as marks, follow the command word.",v[1][0]?" (":"",v[1],v[1][0]?" marks)":"",v[0],v[2][0]?" Data/context: ":"",v[2]);break;
    case T_DEFINE:snprintf(out,size,"Define %s%s%s%s in exact mark-scheme wording, then give one example.",v[0],v[1][0]?" (topic: ":"",v[1],v[1][0]?")":"");break;
    case T_COMPARE:snprintf(out,size,"Compare %s and %s%s%s. Give paired statements for each difference (%s ... ; %s ...), then any similarity.",v[0],v[1],v[2][0]?" in terms of ":"",v[2],v[0],v[1]);break;
    case T_FLOWER:snprintf(out,size,"Flowering plant reproduction: for the %s of a %s flower, say where it is (in words), its function and how it is adapted; link it to pollination or fertilisation.",v[0],given(v[1],"insect-pollinated"));break;
    case T_TRANSPIRE:snprintf(out,size,"Explain the effect on the rate of transpiration when %s is %s%s%s. Give the effect, the explanation (evaporation, water vapour diffusion gradient, stomata) and how it shows in the readings.",v[0],given(v[1],"increased"),v[2][0]?", measured with ":"",v[2]);break;
    case T_PLAN:snprintf(out,size,"Alternative to Practical: plan an investigation into %s.%s%s%s%s Numbered method: independent variable with at least 5 values and how to change it, dependent variable and how/when to measure it, 3 controlled variables and how to keep each constant, control if relevant, repeats and mean, safety, how the results answer the question.",v[0],v[1][0]?" Apparatus: ":"",v[1],v[2][0]?" Marks: ":"",v[2]);break;
    case T_VARIABLES:snprintf(out,size,"Alternative to Practical, investigation: %s. Identify %s. Say how each controlled variable is kept constant and what a suitable control would be.",v[0],given(v[1],"the independent, dependent and controlled variables"));break;
    case T_ERRORS:snprintf(out,size,"Alternative to Practical, experiment: %s.%s%s Give sources of error (why each affects the results) with a matching improvement for each, and how to make the results more reliable.",v[0],v[1][0]?" Problem: ":"",v[1]);break;
    case T_TABLE:snprintf(out,size,"Alternative to Practical data: %s.%s%s Task: %s. Give table headings with units, which variable goes on the x-axis, a sensible scale, plotting and line advice, and describe the trend quoting figures with units.",v[0],v[1][0]?" Variables/units: ":"",v[1],given(v[2],"draw a results table and a graph, describe the trend and conclude"));break;
    case T_CALC:snprintf(out,size,"Calculate the %s from: %s%s%s. Show the formula, the substitution and the answer with units; round to the same decimal places as the data unless told otherwise.",v[0],v[1],v[2][0]?". Units: ":"",v[2]);break;
    case T_DRAW:snprintf(out,size,"Biological drawing / magnification: %s.%s%s%s%s Use magnification = image size / actual size, measure in mm, convert units (1 mm = 1000 um), show working; give drawing rules if a drawing is asked.",v[0],v[1][0]?" Measured: ":"",v[1],v[2][0]?" Actual / magnification: ":"",v[2]);break;
    case T_TEST:snprintf(out,size,"Describe how to test %s for %s: numbered method, reagent, conditions, safety, and the colour for a positive and a negative result.",given(v[1],"a sample"),v[0]);break;
    default:return false;
    }
    return strlen(out)<size-1;
}

int task_calculate(task_id id,const char v[][TASK_VALUE],char *out,size_t size) {
    (void)id;(void)v;if(size)out[0]=0;return 0;
}
