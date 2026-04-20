import tensorflow as tf
import tf2onnx

# Load model WITHOUT compile
model = tf.keras.models.load_model("shirt_model.h5", compile=False)

# Create concrete function
input_signature = [tf.TensorSpec([1, 224, 224, 3], tf.float32, name="input")]

@tf.function
def model_fn(x):
    return model(x)

concrete_func = model_fn.get_concrete_function(input_signature[0])

# Convert to ONNX
model_proto, _ = tf2onnx.convert.from_function(
    concrete_func,
    input_signature=input_signature,
    opset=13,
    output_path="shirt_model.onnx"
)

print("✅ ONNX model created successfully!")