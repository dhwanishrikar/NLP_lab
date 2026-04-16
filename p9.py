import tensorflow as tf
import numpy as np

# 1. Data
eng = ["hello", "world", "india", "water", "food", "sun", "moon", "book", "pen", "school"]
hin = ["\tNamaste\n", "\tduniya\n", "\tbharat\n", "\tpani\n", "\tkhana\n", 
       "\tsuraj\n", "\tchanda\n", "\tkitab\n", "\tkalam\n", "\tschool\n"]

# 2. Tokenizer Maps
in_chars = sorted(list(set("".join(eng))))
tar_chars = sorted(list(set("".join(hin))))

in_idx = {c: i+1 for i, c in enumerate(in_chars)}
tar_idx = {c: i+1 for i, c in enumerate(tar_chars)}
rev_tar = {i: c for c, i in tar_idx.items()}

max_in, max_tar = max(len(s) for s in eng), max(len(s) for s in hin)

# 3. Data Prep
enc_in = np.zeros((len(eng), max_in))
dec_in = np.zeros((len(hin), max_tar))
dec_tar = np.zeros((len(hin), max_tar))

for i, (e, h) in enumerate(zip(eng, hin)):
    for t, c in enumerate(e): enc_in[i, t] = in_idx[c]
    for t, c in enumerate(h):
        dec_in[i, t] = tar_idx[c]
        if t > 0: dec_tar[i, t-1] = tar_idx[c]

# 4. Model Setup
dim = 64
# Encoder
e_inputs = tf.keras.Input(shape=(None,))
e_embed = tf.keras.layers.Embedding(len(in_chars)+1, dim)(e_inputs)
_, h, c = tf.keras.layers.LSTM(dim, return_state=True)(e_embed)
e_states = [h, c]

# Decoder
d_inputs = tf.keras.Input(shape=(None,))
d_embed_layer = tf.keras.layers.Embedding(len(tar_chars)+1, dim)
d_lstm = tf.keras.layers.LSTM(dim, return_sequences=True, return_state=True)
d_dense = tf.keras.layers.Dense(len(tar_chars)+1, activation='softmax')

d_out, _, _ = d_lstm(d_embed_layer(d_inputs), initial_state=e_states)
model = tf.keras.Model([e_inputs, d_inputs], d_dense(d_out))
model.compile(optimizer='adam', loss='sparse_categorical_crossentropy')
model.fit([enc_in, dec_in], dec_tar, batch_size=2, epochs=300, verbose=0)

# 5. Inference Setup
enc_model = tf.keras.Model(e_inputs, e_states)

sh, sc = tf.keras.Input(shape=(dim,)), tf.keras.Input(shape=(dim,))
d_out, dh, dc = d_lstm(d_embed_layer(d_inputs), initial_state=[sh, sc])
dec_model = tf.keras.Model([d_inputs, sh, sc], [d_dense(d_out), dh, dc])

# 6. Translate
def translate(word):
    seq = np.zeros((1, max_in))
    for t, c in enumerate(word): seq[0, t] = in_idx.get(c, 0)
    
    states = enc_model.predict(seq, verbose=0)
    target = np.zeros((1, 1))
    target[0, 0] = tar_idx['\t']
    
    res = ""
    while True:
        out, h, c = dec_model.predict([target] + states, verbose=0)
        idx = np.argmax(out[0, -1, :])
        char = rev_tar.get(idx, '')
        if char == '\n' or len(res) > max_tar: break
        res += char
        target[0, 0], states = idx, [h, c]
    return res

print("hello ->", translate("hello"))
print("india ->", translate("india"))
