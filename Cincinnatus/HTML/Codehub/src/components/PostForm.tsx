import { useState, type FormEvent } from "react";
import type { Post } from "../types/Post";

type PostFormProps = {
  onCreatePost: (post: Omit<Post, "likes">) => void;
};

export function PostForm({ onCreatePost }: PostFormProps) {
  const [titulo, setTitulo] = useState("");
  const [descripcion, setDescripcion] = useState("");
  const [codigo, setCodigo] = useState("");

  const handleSubmit = (event: FormEvent<HTMLFormElement>) => {
    event.preventDefault();

    if (!titulo.trim() || !descripcion.trim() || !codigo.trim()) {
      return;
    }

    onCreatePost({ titulo, descripcion, codigo });

    setTitulo("");
    setDescripcion("");
    setCodigo("");
  };

  return (
    <form className="campos" onSubmit={handleSubmit}>
      <label>
        <span>Título</span>
        <input
          type="text"
          value={titulo}
          onChange={(event) => setTitulo(event.target.value)}
          placeholder="Ej. Validar un formulario en React"
          required
        />
      </label>

      <label>
        <span>Descripción</span>
        <textarea
          value={descripcion}
          onChange={(event) => setDescripcion(event.target.value)}
          placeholder="¿Qué hace y cuándo resulta útil?"
          rows={3}
          required
        />
      </label>

      <label>
        <span>Código</span>
        <textarea
          className="codigo-input"
          value={codigo}
          onChange={(event) => setCodigo(event.target.value)}
          placeholder="Pega aquí tu fragmento de código"
          rows={6}
          required
        />
      </label>

      <div className="form-actions">
        <p>Comparte código claro y fácil de reutilizar.</p>
        <button className="publicar" type="submit">Publicar aporte <span aria-hidden="true">↗</span></button>
      </div>
    </form>
  );
}
