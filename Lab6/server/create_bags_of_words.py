import pickle
import numpy as np
from scipy.sparse import csr_matrix
import os
import math
from config import *

dict_of_words = {}
words_in_files = {}

with open(PATH_TO_DICTS_AND_MATRICES + "dictionary.pkl", 'rb') as file:
    dict_of_words = pickle.load(file)

with open(PATH_TO_DICTS_AND_MATRICES + "words_usage.pkl", 'rb') as file:
    words_in_files = pickle.load(file)

row = []
col = []
data = []
curr_file = 0

begin_of_vector = 0

all_processed_files = os.listdir(PATH_TO_PROCESSED_ARTICLES) 
for f in all_processed_files:
    with open(PATH_TO_PROCESSED_ARTICLES + f, 'rb') as file:
        words = pickle.load(file)

    for i, k in enumerate(dict_of_words):
        if k in words:
            row.append(i)
            col.append(curr_file)
            data.append(words[k] * math.log(len(all_processed_files)/words_in_files[k]))
    
    length = math.sqrt(sum(v**2 for v in data[begin_of_vector:]))
    for i in range(begin_of_vector, len(data)):
        data[i] /= length

    curr_file += 1
    print(f"processed {curr_file} files")
    begin_of_vector = len(data)

A = csr_matrix((data, (row, col)), shape = (50000, len(all_processed_files)), dtype = np.float32)

with open(PATH_TO_DICTS_AND_MATRICES + "A.pkl", "wb") as out:
    pickle.dump(A, out)
    