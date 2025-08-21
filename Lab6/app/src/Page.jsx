function Page(props) {
    return (
        <div className="page-tile">
            <div className="fit">{props.fit > 0 ? `${props.fit} %` : ' '}</div>
            <div className="links">
                <h3>{props.title}</h3>
                <a href={props.link}>{props.link}</a>
            </div>
        </div>
    )
}

export default Page;